import threading
import serial
import time
from collections import deque

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation


# =========================
# 配置区
# =========================
SERIAL_PORT = 'COM14'      # 改成你的串口号
BAUD_RATE = 115200
MAX_HISTORY = 200         # 保留最近200条
READ_TIMEOUT = 1


# =========================
# 全局共享数据
# =========================
time_buffer = deque(maxlen=MAX_HISTORY)
value_buffer = deque(maxlen=MAX_HISTORY)

data_lock = threading.Lock()
running = True


# =========================
# 串口读取线程
# =========================
def serial_read_thread():
    global running

    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=READ_TIMEOUT)
        print(f"[INFO] Opened {SERIAL_PORT} @ {BAUD_RATE}")
    except Exception as e:
        print(f"[ERROR] Failed to open serial port: {e}")
        running = False
        return

    while running:
        try:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if not line:
                continue

            # 期望格式: timestamp,value
            parts = line.split(',')
            if len(parts) != 2:
                print(f"[WARN] Bad format: {line}")
                continue

            try:
                t = int(parts[0])
                v = float(parts[1])
            except ValueError:
                print(f"[WARN] Parse failed: {line}")
                continue

            with data_lock:
                time_buffer.append(t)
                value_buffer.append(v)

        except Exception as e:
            print(f"[ERROR] Serial read error: {e}")
            time.sleep(0.1)

    ser.close()
    print("[INFO] Serial port closed.")


# =========================
# 绘图线程
# =========================
def plot_thread():
    fig, ax = plt.subplots()
    line, = ax.plot([], [], linewidth=2)

    ax.set_title("Real-time Sensor Data")
    ax.set_xlabel("Timestamp")
    ax.set_ylabel("Value")
    ax.grid(True)

    def update(frame):
        with data_lock:
            x = list(time_buffer)
            y = list(value_buffer)

        if len(x) == 0:
            return line,

        line.set_data(x, y)

        # 自动调整坐标轴范围
        ax.set_xlim(min(x), max(x) if max(x) > min(x) else min(x) + 1)

        y_min = min(y)
        y_max = max(y)
        if y_max == y_min:
            ax.set_ylim(y_min - 1, y_max + 1)
        else:
            margin = (y_max - y_min) * 0.1
            ax.set_ylim(y_min - margin, y_max + margin)

        return line,

    ani = FuncAnimation(fig, update, interval=50, blit=True, cache_frame_data=False)

    def on_close(event):
        global running
        running = False
        print("[INFO] Plot window closed.")

    fig.canvas.mpl_connect('close_event', on_close)

    plt.show()


# =========================
# 主函数
# =========================
def main():
    reader = threading.Thread(target=serial_read_thread, daemon=True)
    reader.start()

    # 主线程跑绘图
    plot_thread()

    # 等待读线程退出
    reader.join(timeout=1.0)
    print("[INFO] Program exited.")


if __name__ == '__main__':
    main()