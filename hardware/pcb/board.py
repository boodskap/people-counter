"""People counter board for this counter's own copy of the indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# The XIAO lies with its USB socket toward the cable slot (to the left). The cable's plug lies above the board
# at x -16 to 10, y 62 to 74, so only flat parts may go there.
b = Board("people_counter", "People counter board",
          outline=[(-32, 54.7), (-14.7, 54.7), (-14.7, 41.7, .5), (32, 41.7), (32, 76.7), (-32, 76.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-12.9, 43.9, 2.2), (-22.0, 62.5, 2.2)],
          texts=[("PHONE CHARGER'S PLUG", -4, 68, {"size": 1.0})],
          notes=["Pins as in people_counter.ino: D6 SCL, D7 SDA, D0 joined to GND by the jumper on J3 (firmware's pull-up).",
                 "The phone charger plugs into the XIAO's own USB socket. R6 drains the charger after a power cut."])
b.core(xiao=(21.2, 67.4), wio=(-0.4, 51.0), rot=90, d0="OTHER WAY", d6="SCL", d7="SDA")
b.battery(plug=(-28.8, 58.4), fet=(17.0, 55.6), res=(21.6, 55.6))
b.radio_caps(c10u=(17.6, 44.0), c100n=(22.4, 44.0))
B = "Drains the phone charger after a power cut"
b.res("R6", "1k", {1: "+5V", 2: "GND"}, (27.0, 55.6), 0, "1206", block=B)
b.jst("J2", "XH", 4, "DISTANCE", {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA"}, (-27.6, 72.6), 0, {1: "3V", 2: "G", 3: "CL", 4: "DA"}, "Distance sensor (VL53L1X board)")
b.add("J3", "Connector_Generic:Conn_01x02", "Connector_PinHeader_2.54mm:PinHeader_1x02_P2.54mm_Vertical", "SWAP IN/OUT", {1: "OTHER WAY", 2: "GND"},
      (20.0, 49.8), 90, "Pin header 1x2, 2.54 mm, with a jumper cap", "Jumper on: in and out swapped", "Swaps in and out")
run(b)
