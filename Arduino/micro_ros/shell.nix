{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = [
    (pkgs.python314.withPackages (ps: [
      ps.pyserial
    ]))
  ];
shellHook = 
''
echo "Run following to compile and upload"

echo "arduino-cli compile --fqbn esp32:esp32:esp32 ."

echo "arduino-cli upload --fqbn esp32:esp32:esp32 --port /dev/ttyACM0 ."
'';
}


# export PYTHONPATH="$(python3 -c 'import sys; print(":".join(p for p in sys.path if "site-packages" in p))')${PYTHONPATH:+:$PYTHONPATH}"
