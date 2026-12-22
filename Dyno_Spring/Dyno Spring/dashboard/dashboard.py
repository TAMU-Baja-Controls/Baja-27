"""
Dyno dashboard - shows every NAME=value pair the Mega sends.

Run:  python dashboard.py COM5                     (Windows)
      python3 dashboard.py /dev/cu.usbmodem14101   (Mac)
"""
import sys
import threading
import tkinter as tk

import serial  # pip install pyserial

PORT = sys.argv[1] if len(sys.argv) > 1 else "COM5"
BAUD = 115200
COLUMNS = 3

latest = {}               # newest value for each name
lock = threading.Lock()


def read_serial(ser):
    """Runs in the background: reads lines and stores the newest values."""
    while True:
        line = ser.readline().decode(errors="ignore").strip()
        values = dict(part.split("=", 1) for part in line.split(",") if "=" in part)
        if values:
            with lock:
                latest.update(values)


def pretty(name, value):
    if name.startswith("SW"):
        return "ON" if value == "1" else "OFF"
    return value


def main():
    ser = serial.Serial(PORT, BAUD, timeout=1)
    threading.Thread(target=read_serial, args=(ser,), daemon=True).start()

    root = tk.Tk()
    root.title(f"Dyno dashboard ({PORT})")
    tk.Button(root, text="Tare load cell", font=("Arial", 14),
              command=lambda: ser.write(b"t")).grid(row=0, column=0, columnspan=COLUMNS, pady=8)

    tiles = {}  # name -> value label

    def refresh():
        with lock:
            snapshot = dict(latest)
        for name, value in snapshot.items():
            if name not in tiles:  # first time we see this name: make a tile
                i = len(tiles)
                frame = tk.Frame(root, relief="groove", borderwidth=2, padx=20, pady=10)
                frame.grid(row=1 + i // COLUMNS, column=i % COLUMNS, sticky="nsew", padx=6, pady=6)
                tk.Label(frame, text=name, font=("Arial", 12)).pack()
                tiles[name] = tk.Label(frame, font=("Arial", 28, "bold"), width=8)
                tiles[name].pack()
            tiles[name].config(text=pretty(name, value))
        root.after(100, refresh)

    refresh()
    root.mainloop()


if __name__ == "__main__":
    main()