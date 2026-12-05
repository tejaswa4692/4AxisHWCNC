# 4 Axis hot wire CNC foam cutter

I work a LOT on UAVs and i absolutely love em, But one thing that holds me back is sweep, taper and washout in wings, its always super hard to get them right manually,
And at the scale at whcih i crash these aircrafts i need a quick and easy solution to manufacturer wings fast with taper and sweep (also i want a cool addition for my homelab : P)
Hence, i decide to make this hot wire cnc which has one of the best wire spool ive seen tbh

Before starting the build i watched a lot of videos on this to get inspiration for my own design

![Project Screenshot](assets/Assembly2.png)

I am making this with parts i already own and some im trying to get hc to sponsor this project aswell

---

## Tech stack

- I am using an arduino uno running GRBL fork as main firmware for this
- Arduino UNO compatible 4 axis shield for CNC based machines
- 2 12V PSU one to power motors and arduino and other to power the ESC that controls the ESC
- My custom designed wire wrapper assembly that is inspired by how those aluminum tape measures work to provide tension on the wire
- Rigid gantrys and parts printed with PETG to ensure toughness and heat resistance

---

## The X axis

The X axis is made with smooth rods and linear bearings for inexpensive kinematics, I am using custom 3D prints with copper lead nuts with heatset inserts in it with M3 screws to secure it in place

The linear bearings are pressfitted and hotglued in place

Using a 40mm nema 17 motor to move this axis

![Project Screenshot](assets/3.png)

---

## The Y axis

The Y axis is 2 different assemblies for each Y axis, One is the extruder side and other is the holder side

I will refer to them as A1 and A2

### A1

![Project Screenshot](assets/1.png)

This assembly is the extruder side assembly, it has a volcano nozzle in which the nichrome wire easily slides in and out of

I have made a custom wire spool that uses a radial leaf spring to wrap the nichrome wire around itself and is one of the ***best*** i have found on internet yet

![Project Screenshot](assets/4.png)

### A2

![Project Screenshot](assets/2.png)

This is the same as A1 but this has just a stainless steel wire formed into a hook to hold nichrome wire in place and conduct electricity to it

---

> **This concludes the entire assembly of this along with a simple 4 axis firmware for it**

---

## The wiring

- Each motor can be attached to ANY one of the stepper driver in the shield as they can be configured later via tweaking the firmware
- 12V PSU wires go to both the shield and arduino UNO, This should be connected in parallel
- Then 12V from other PSU goes in the brushed ESC connected to nichrome wire ends
- and that ESC is controlled by a servo tester, You can alternatively use a flysky receiver which i will be using for initial tests

![Project Screenshot](assets/Wiring.png)
Note that i currently have not added that on which pin will ESC be connected, the thing is that i currently dont know for sure myself claude did tell me a pin is free but im not adding in diagram, When i ship the build i will remember to update everything

## Things i paid extra attention to

- Made sure that the 0 point of the nozzle is the 0 point of the ply aswell
- Printed the wire spool in real life and made sure it works as intended, this required multiple iteration to get right but i was able to get it dialed in 

## CAD

[![Onshape](https://img.shields.io/badge/Onshape-View_Assembly-4A90D9?style=for-the-badge)](https://cad.onshape.com/documents/7b2f89768909f267e966fad7/w/6c2760dcf67bc5839bd93b08/e/58e27ba7893451faffc6d2b2?renderMode=0&uiState=6b0eadd591f356087a4b8271)

Full assembly is available in Onshape: [Open the CAD assembly](https://cad.onshape.com/documents/7b2f89768909f267e966fad7/w/6c2760dcf67bc5839bd93b08/e/58e27ba7893451faffc6d2b2?renderMode=0&uiState=6b0eadd591f356087a4b8271)
