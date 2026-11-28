# 形态可变双旋翼两栖无人机

## 项目说明

本项目围绕环形骨架与可展开机臂，构建可在紧凑和展开形态间切换的双旋翼无人机，并集成陆地行走与手机蓝牙控制能力。飞行部分基于 INAV 7.1.2 和 F4Wing Mini 飞控配置；陆地行走部分使用 ESP32、L298N 与 N20 电机控制。

资料包括 INAV 配置与固件、陆地行走 Arduino 工程、硬件清单、项目概述、发明日志、查新报告、展板、项目照片和实验视频。

## 目录导航

- `source/1.飞行功能/`：INAV CLI 配置、飞控固件和地面站软件。
- `source/2.陆地行走/`：ESP32/Arduino 行走控制工程。
- `source/硬件.docx`：飞控、电机、电调、电池、舵机和地面行走模块清单。
- `source/models/2d/`：二维结构模型资料。
- `figures/project-photos/`：装配与项目过程照片。
- `figures/experiments/`：实验演示视频。
- `drafts/project-overview/`：总体设计、技术指标、测试与展望。
- `drafts/logs-and-papers/`：发明日志与查新报告。
- `outputs/poster/`：项目展示 PPTX。
- `documents/`：Blinker 手机端配置步骤等补充文档。
- `archive/`：原始提交压缩包；保留完整来源。

## 使用提示

飞行控制配置直接影响安全性。写入固件或导入 INAV CLI 前，请先备份当前飞控配置并在无桨状态完成电机方向、传感器、失控保护与倾转/折叠机构的地面测试。
