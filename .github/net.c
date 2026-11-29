name: Build 3DS
on: [push, workflow_dispatch]
jobs:
  build:
    runs-on: ubuntu-latest
    container: devkitpro/devkitarm:latest
    steps:
      - uses: actions/checkout@v4
      - name: Unzip and Build
        run: |
          apt-get update && apt-get install -y unzip
          unzip -o *.zip
          cd ao3-3ds || cd */
          cp -f ../net.c source/net.c
          make
      - uses: actions/upload-artifact@v4
        with:
          name: ao3-3ds-build
          path: "**/*.3dsx"
