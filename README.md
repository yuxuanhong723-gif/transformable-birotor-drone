# Transformable Amphibious Bi-rotor Drone

> 中文版说明见 [README.zh-CN.md](README.zh-CN.md).

A bi-rotor drone built around a **ring-shaped frame with deployable arms**, so it can switch between a compact and an expanded configuration. It also integrates **ground walking/driving** and **Bluetooth control from a phone**.

- **Flight:** INAV 7.1.2 on an F4Wing Mini flight controller (INAV CLI configuration + firmware).
- **Ground locomotion:** ESP32 + L298N motor driver + N20 gear motors (Arduino project).
- **Phone control:** Blinker app configuration (see `documents/`).

The materials include the INAV configuration and firmware, the ground-walking Arduino project, hardware bill of materials, project overview, invention log, novelty-search report, poster, project photos and experiment videos.

## Repository structure

```text
├─ source/
│  ├─ 1.飞行功能/          # Flight: INAV CLI config, flight-controller firmware, INAV ground-station (Configurator) package
│  ├─ 2.陆地行走/          # Ground walking: ESP32/Arduino project (xyj.ino)
│  ├─ 硬件.docx            # Hardware list: FC, motors, ESCs, battery, servos, ground module
│  └─ models/2d/           # 2D structural drawings
├─ figures/
│  ├─ project-photos/      # assembly and process photos
│  └─ experiments/         # experiment videos
├─ drafts/
│  ├─ project-overview/    # overall design, specifications, tests and outlook
│  └─ logs-and-papers/     # invention log and novelty-search report
├─ outputs/poster/         # project poster (PPTX)
├─ documents/              # Blinker phone-app setup steps, etc.
└─ archive/                # extracted copy of the original submission package
```

## Safety note

Flight-controller settings directly affect safety. Before flashing firmware or importing the INAV CLI dump, back up your current configuration and do ground tests **with props removed**: motor direction, sensors, failsafe, and the tilting/folding mechanism.

## Tools & technologies

INAV 7.1.2, F4Wing Mini FC, ESP32, Arduino, L298N, N20 motors, Blinker (phone Bluetooth control), 2D CAD.

## Not included (file size limits)

- `archive/甘骐瑞_双旋翼可折叠两栖无人机项目结束后需提交的材料.zip` (≈313 MB) – the original submission zip. It exceeds GitHub's 100 MB per-file limit; its extracted contents are already in `archive/`.
