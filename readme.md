# MuxCore

**MuxCore** is a high-performance network service multiplexer written in C++.

## Description

MuxCore acts as a service hub that opens multiple listen ports based on configuration. Each port represents a different service. All data received on these disparate ports is consolidated and multiplexed towards a target application or exit point. 

This architecture allows multiple independent services to communicate through a single managed output channel, optimizing network infrastructure, simplifying firewall rules, and providing a centralized point for monitoring and orchestration.

## Features

- **Multi-Port Listening:** Concurrently manage N ports, each with its own service definition.
- **Dynamic Configuration:** Controlled via INI files for easy management.
- **High Performance:** Built with modern C++17, Boost, and spdlog.
- **Clean Architecture:** Modular design using the Application/Service pattern.

## How to use

Check the `config.ini` for examples on how to define your services and ports.

```bash
./MuxCore --config config.ini
```