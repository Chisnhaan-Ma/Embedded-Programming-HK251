import serial
import re
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# ────────────────────────────────────────────
#  Lưu dữ liệu 4 giá trị cho đồ thị
# ────────────────────────────────────────────
s1_temp = []
s1_humi = []
s2_temp = []
s2_press = []

MAX_POINTS = 1000  # số điểm hiển thị tối đa

# ────────────────────────────────────────────
#  HÀM XỬ LÝ MỘT DÒNG UART
# ────────────────────────────────────────────
# Lists để lưu dữ liệu
s1_temp, s1_humi = [], []
s2_temp, s2_press = [], []

# ────────────────────────────────────────────
#  REGEX MỚI CHO SENSOR 1 VÀ SENSOR 2
# ────────────────────────────────────────────
pattern_sensor1 = re.compile(
    r"(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2})\s*\|\s*Sensor = HS3001\s*\|\s*Temp = ([0-9.\-]+)\s*\|\s*Humidity = ([0-9.\-]+)"
)

pattern_sensor2 = re.compile(
    r"(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2})\s*\|\s*Sensor 2 = ICP10101\s*\|\s*Temp = ([0-9.\-]+)\s*\|\s*Pressure = ([0-9.\-]+)"
)

# Mở file log global
log_file = open("data.log", "a")  # mở file append mode

def process_uart_line(line: str, ser=None):
    line = line.strip()
    if not line:
        return

    # Handshake
    if "Handshake" in line:
        if ser:
            ser.write(b"ACK\n")
        print(">> Laptop received 'Handshake', sent 'ACK'")
        #log_file.write(">> Received Handshake, sent 'ACK'\n")
        #log_file.flush()
        return

    # SENSOR 1
    match1 = pattern_sensor1.match(line)
    if match1:
        timestamp = match1.group(1)
        temp = float(match1.group(2))
        humi = float(match1.group(3))
        s1_temp.append(temp)
        s1_humi.append(humi)
        log_line = f"[{timestamp}] HS3001 | Temp = {temp:.2f}, Humidity = {humi:.3f}"
        print(log_line)
        log_file.write(log_line + "\n")
        log_file.flush()
        return

    # SENSOR 2
    match2 = pattern_sensor2.match(line)
    if match2:
        timestamp = match2.group(1)
        temp = float(match2.group(2))
        press = float(match2.group(3))
        s2_temp.append(temp)
        s2_press.append(press)
        log_line = f"[{timestamp}] ICP10101 | Temp = {temp:.2f}, Pressure = {press:.4f}"
        print(log_line)
        log_file.write(log_line + "\n")
        log_file.flush()
        return

    # Không đúng format
    print("[UNKNOWN]", line)
    log_file.write("[UNKNOWN] " + line + "\n")
    log_file.flush()
# ────────────────────────────────────────────
#  Vẽ 4 đồ thị realtime
# ────────────────────────────────────────────
fig, axs = plt.subplots(2, 2, figsize=(12, 8))

def update(frame, ser):
    try:
        line = ser.readline().decode(errors="ignore").strip()
        if line:
            process_uart_line(line, ser)
    except:
        pass

    # Giới hạn số điểm
    def limit_list(lst):
        if len(lst) > MAX_POINTS:
            del lst[0]
        return lst

    limit_list(s1_temp)
    limit_list(s1_humi)
    limit_list(s2_temp)
    limit_list(s2_press)

    # Sensor 1 Temp
    axs[0,0].cla()
    axs[0,0].plot(s1_temp, 'r')
    axs[0,0].set_title("Sensor1 Temp")
    axs[0,0].set_ylabel("°C")
    axs[0,0].grid(True)

    # Sensor 1 Humidity
    axs[0,1].cla()
    axs[0,1].plot(s1_humi, 'b')
    axs[0,1].set_title("Sensor1 Humidity")
    axs[0,1].set_ylabel("%")
    axs[0,1].grid(True)

    # Sensor 2 Temp
    axs[1,0].cla()
    axs[1,0].plot(s2_temp, 'r')
    axs[1,0].set_title("Sensor2 Temp")
    axs[1,0].set_ylabel("°C")
    axs[1,0].grid(True)

    # Sensor 2 Pressure
    axs[1,1].cla()
    axs[1,1].plot(s2_press, 'g')
    axs[1,1].set_title("Sensor2 Pressure")
    axs[1,1].set_ylabel("Pa")
    axs[1,1].grid(True)

    plt.tight_layout()

# ────────────────────────────────────────────
#  MAIN
# ────────────────────────────────────────────
def main():
    ser = serial.Serial("COM8", 9600, timeout=0.1)
    print("Đang đọc UART từ COM8 (9600 baud)...")

    ani = FuncAnimation(fig, update, fargs=(ser,), interval=500)
    plt.show()

if __name__ == "__main__":
    try:
        main()
    finally:
        log_file.close()
