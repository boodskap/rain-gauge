"""Rain gauge board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left part stops at y = 10.3: that leaves the tray's opening at (-22, 14) free, where the cables come up.
b = Board("rain_gauge", "Rain gauge board",
          outline=[(-17.5, -19), (9.2, -19, 0), (9.2, -20), (34, -20, 4.5), (34, 20, 4.5), (9.2, 20), (9.2, 10.3, 0), (-17.5, 10.3)],
          notes=["Pins as in rain_gauge.ino: D6 reads the reed switch of the tipping bucket, closed = LOW. D0 and D7 are free."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0=None, d6="BUCKET", d7=None)
b.battery(plug=(3.3, 4.4), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.6, -5.2), switch=(-7.6, 4.4), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Reed switch of the tipping bucket"
# Four pins, so that this plug can't go into the panel's or the heat switch's socket. The two in the middle stay empty.
b.jst("J4", "XH", 4, "RAIN", {1: "REED", 2: None, 3: None, 4: "GND"}, (-7.6, -15.3), 0, {1: "SW", 4: "G"}, B)
# The switch stays closed for as long as the bucket rests on that side, so its pull-up is large
b.res("R2", "470k", {1: "+3V3", 2: "BUCKET"}, (22.6, -12.6), 90, block=B)
b.res("R3", "1k", {1: "BUCKET", 2: "REED"}, (14.4, -12.6), 90, block=B)
b.cap("C3", "10nF", {1: "BUCKET", 2: "GND"}, (18.4, -12.6), 90, block=B)
b.radio_caps(c10u=(28.5, -5.0), c100n=(24.6, -5.4), rot10=90, rot100=90)
run(b)
