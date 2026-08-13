# Compilation
To compile, use `make`

# Running
After compiling, run using:\
`./tuyadaemon [OPTION...]`

options include:
```
  -d, --daemon               Run as daemon
  -i, --device=DEVICE_ID     Device ID (mandatory)
  -p, --product=PRODUCT_ID   Product ID (mandatory)
  -s, --secret=DEVICE_SECRET Device Secret (mandatory)
  -?, --help                 Give this help list
      --usage                Give a short usage message
```

# Branches
- **rutx-packages**\
  code is made into packages for a RUTX router (includes library package for Tuya SDK, package for the daemon itself and Lua code for an API to interact with the UCI configuration file of the daemon with HTTP requests)

- **esp-controller-pc**\
  program no longer periodically sends data, it is used to interact with an ESP microcontroller through Tuya Cloud events. Tested and working on an Ubuntu device

- **esp-controller**\
  OpenWrt version of the previously mentioned branch