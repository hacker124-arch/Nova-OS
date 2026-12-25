# Nova OS

Nova OS is an AMD64 operating-system project built directly on the upstream [LiberNT](https://github.com/LiberNT/LiberNT) source tree.

LiberNT is an actively developed, free NT operating system with its own kernel, HAL, drivers, boot infrastructure, user-mode components and desktop environment. Nova uses LiberNT as its operating-system base rather than checking out ReactOS separately.

## Current direction

- **Base:** LiberNT
- **Architecture:** AMD64 / x86_64
- **Build:** LiberNT RosBE toolchain, CMake and Ninja
- **ISO target:** `ninja liberntiso`
- **Nova standalone application:** Boot Icon Changer only
- **Desktop and Start menu:** supplied by the LiberNT desktop environment; the removed Nova prototype shell is not used.

## Repository layout

```text
Nova-OS/
├── apps/
│   └── nova-boot-icon-changer/
└── .github/
    └── workflows/
        ├── build-iso.yml
        └── build-nova-programs.yml
```

## Pinned operating-system source

- Upstream repository: [LiberNT/LiberNT](https://github.com/LiberNT/LiberNT)
- Pinned revision: `dfaa8083c3f834c047bec75366ca5ef6d845cea6`
- Build workflow: `.github/workflows/build-iso.yml`
- Output artifact: `nova-os-libernt-amd64-iso`

The ISO workflow uses LiberNT's documented RosBE bootstrap, configures an AMD64 Release build, builds the required submodules, and runs the upstream `liberntiso` target. It also uploads a SHA-256 checksum and build diagnostics.

## Nova Boot Icon Changer

The only Nova application retained in this repository is `apps/nova-boot-icon-changer`. Its Windows x64 build is produced separately by `.github/workflows/build-nova-programs.yml`.

The application is currently distributed as a standalone executable. Embedding it into LiberNT's installed desktop and connecting it to the actual boot configuration remains separate integration work.

## Important

LiberNT is actively developed and its own project labels its published builds as pre-releases for testing. Test Nova OS images in a virtual machine before considering any physical installation.

## Licensing

LiberNT is licensed under GPL-3.0, while inherited files retain their original licenses. Preserve upstream notices and comply with the applicable licenses when redistributing modified source or binaries. Nova-specific code should retain its own license notice.
