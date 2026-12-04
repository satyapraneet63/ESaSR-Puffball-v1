#!/usr/bin/env python3
"""
Log the squeeze_switch.ino serial output to CSV, then plot it.

  Record:  python squeeze_logger.py /dev/ttyACM0          (Ctrl+C to stop -> saves + plots)
  Replot:  python squeeze_logger.py --plot squeeze_log.csv

Install:  pip install pyserial matplotlib
Close the Arduino IDE Serial Monitor/Plotter first, only one program can hold the port.
Ports: Linux /dev/ttyACM0 or /dev/ttyUSB0, macOS /dev/cu.usbmodem*, Windows COM3 etc.
"""
import argparse
import csv
import re
import sys
import time
from datetime import datetime

LINE_RE = re.compile(r"raw:(\d+)\s+smooth:(\d+)\s+on:(\d+)\s+off:(\d+)\s+state:(\d+)")
FIELDS = ["t_s", "raw", "smooth", "on", "off", "squeezed"]


def record(port, baud, out_path):
    import serial

    ser = serial.Serial(port, baud, timeout=1)
    time.sleep(2)               # board resets when the port opens
    ser.reset_input_buffer()    # drop the startup garbage
    t0 = time.monotonic()
    n = 0
    print(f"Logging {port} @ {baud} -> {out_path}  (Ctrl+C to stop)")
    with open(out_path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(FIELDS)
        try:
            while True:
                line = ser.readline().decode(errors="ignore")
                m = LINE_RE.search(line)
                if not m:
                    continue
                raw, smooth, on, off, state = map(int, m.groups())
                w.writerow([f"{time.monotonic() - t0:.3f}", raw, smooth, on, off, int(state > 500)])
                n += 1
                if n % 100 == 0:
                    f.flush()
                    print(f"\r{n} samples  raw={raw:4d} smooth={smooth:4d} "
                          f"{'SQUEEZED' if state > 500 else 'released'}   ", end="")
        except KeyboardInterrupt:
            pass
    ser.close()
    print(f"\nSaved {n} samples to {out_path}")


def plot(path):
    import matplotlib.pyplot as plt

    t, raw, smooth, sq = [], [], [], []
    on = off = None
    with open(path) as f:
        for row in csv.DictReader(f):
            t.append(float(row["t_s"]))
            raw.append(int(row["raw"]))
            smooth.append(int(row["smooth"]))
            sq.append(int(row["squeezed"]))
            on, off = int(row["on"]), int(row["off"])
    if not t:
        sys.exit("No samples in file.")

    fig, ax = plt.subplots(figsize=(14, 5))
    ax.fill_between(t, 0, 1023, where=[s == 1 for s in sq], step="post",
                    color="tab:orange", alpha=0.12, label="squeezed")
    ax.plot(t, raw, lw=0.6, color="0.65", label="raw")
    ax.plot(t, smooth, lw=1.4, color="tab:blue", label="smoothed")
    ax.axhline(on, ls="--", lw=1, color="tab:red", label=f"ON {on}")
    ax.axhline(off, ls="--", lw=1, color="tab:green", label=f"OFF {off}")
    ax.set_ylim(0, 1050)
    ax.set_xlabel("time (s)")
    ax.set_ylabel("ADC value")
    ax.set_title(f"{path}: {len(t)} samples, {t[-1]:.1f} s")
    ax.legend(loc="upper right", ncol=5, fontsize=9)
    fig.tight_layout()
    png = path.rsplit(".", 1)[0] + ".png"
    fig.savefig(png, dpi=150)
    print(f"Plot saved to {png}")
    plt.show()  # zoom/pan with the toolbar


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("port", nargs="?", help="serial port, e.g. /dev/ttyACM0")
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--out", default=f"squeeze_log_{datetime.now():%Y%m%d_%H%M%S}.csv")
    p.add_argument("--plot", metavar="CSV", help="just plot an existing CSV")
    a = p.parse_args()

    if a.plot:
        plot(a.plot)
    elif a.port:
        record(a.port, a.baud, a.out)
        plot(a.out)
    else:
        p.error("give a serial port to record, or --plot FILE.csv")