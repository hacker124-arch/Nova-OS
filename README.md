# Nova OS

Nova OS is a 64-bit x86_64 operating-system project based on the ReactOS codebase.

The project aims to provide a ReactOS-derived operating system with Nova branding, a custom desktop shell, and native utilities. The operating-system build uses upstream ReactOS source; Nova applications are maintained separately in this repository.

## Repository layout

```text
Nova-OS/
├── README.md
└── .github/
    └── workflows/
        ├── build-iso.yml
        ├── build-nova-shell.yml
        ├── build-nova-terminal.yml
        ├── build-nova-store.yml
        ├── build-nova-disk-management.yml
        └── build-nova-boot-icon-changer.yml
```

## Build source

- Upstream: [reactos/reactos](https://github.com/reactos/reactos)
- Pinned source revision: `1a3f374a7afc72d3ccccf9e5ee242532a747b69e`
- Target: AMD64 / x86_64
- ISO workflow: `.github/workflows/build-iso.yml`

The ISO workflow checks out the pinned ReactOS revision and builds its bootable installation ISO using CMake and Ninja.

## Nova applications

Independent workflows are provided for Nova Shell, Nova Terminal, Nova Store, Nova Disk Management, and Nova Boot Icon Changer. Each expects a real CMake project under `apps/<application-name>/CMakeLists.txt`. Until that source exists, its workflow reports the application as not yet available and does not create a placeholder executable.

## Milestones

1. Build and boot an unmodified AMD64 ReactOS baseline.
2. Verify BIOS and UEFI boot.
3. Add Nova branding and the Nova desktop shell.
4. Implement the Nova applications.
5. Add and validate VMware guest integration.
6. Investigate and implement WoW64 support.

## Licensing

ReactOS is licensed under GNU GPL version 2. Preserve applicable upstream copyright and license notices when redistributing modified source or binaries. Nova-specific files should carry their own appropriate license notices.
