#!/usr/bin/env python3

import math
import subprocess
import sys
import time
from pathlib import Path


DEFAULTS = {
    "world_name": "world_dynamic_gudiance",
    "target_name": "guidance_target",
    "x": 45.000301361083984,
    "y": -4.4581599523141335e-10,
    "z_initial": 54.461200714111328,
    "roll": 3.1415899979989477,
    "pitch": 1.57079000476762,
    "yaw": 3.1415899979989477,
    "initial_speed": 1.0,
    "acceleration": 0.5,
    "update_rate": 20.0,
}


def load_config(path: Path) -> dict:
    config = DEFAULTS.copy()
    if not path.exists():
        return config

    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line.split("#", 1)[0].strip()
        if not line or "=" not in line:
            continue
        key, value = [part.strip() for part in line.split("=", 1)]
        if key in {"world_name", "target_name"}:
            config[key] = value
        elif key in config:
            config[key] = float(value)
    return config


def rpy_to_quaternion(roll: float, pitch: float, yaw: float) -> tuple[float, float, float, float]:
    cr = math.cos(roll * 0.5)
    sr = math.sin(roll * 0.5)
    cp = math.cos(pitch * 0.5)
    sp = math.sin(pitch * 0.5)
    cy = math.cos(yaw * 0.5)
    sy = math.sin(yaw * 0.5)

    w = cr * cp * cy + sr * sp * sy
    x = sr * cp * cy - cr * sp * sy
    y = cr * sp * cy + sr * cp * sy
    z = cr * cp * sy - sr * sp * cy
    return x, y, z, w


def pose_message(config: dict, z: float) -> str:
    qx, qy, qz, qw = rpy_to_quaternion(config["roll"], config["pitch"], config["yaw"])
    return (
        f'name: "{config["target_name"]}" '
        f'position {{ x: {config["x"]:.12f} y: {config["y"]:.12f} z: {z:.12f} }} '
        f'orientation {{ x: {qx:.12f} y: {qy:.12f} z: {qz:.12f} w: {qw:.12f} }}'
    )


def set_target_pose(config: dict, z: float) -> None:
    service = f'/world/{config["world_name"]}/set_pose'
    result = subprocess.run(
        [
            "gz",
            "service",
            "-s",
            service,
            "--reqtype",
            "gz.msgs.Pose",
            "--reptype",
            "gz.msgs.Boolean",
            "--timeout",
            "1000",
            "--req",
            pose_message(config, z),
        ],
        capture_output=True,
        text=True,
        check=False,
        timeout=2.0,
    )
    if result.returncode != 0:
        print(f"[dynamic_target] set_pose failed: {result.stderr.strip()}", flush=True)


def main() -> int:
    cfg_path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).with_name("dynamic_params.cfg")
    config = load_config(cfg_path)

    update_rate = max(1.0, config["update_rate"])
    dt = 1.0 / update_rate
    start_time = time.monotonic()

    print(
        f"[dynamic_target] world={config['world_name']} target={config['target_name']} "
        f"z0={config['z_initial']} v0={config['initial_speed']} acceleration={config['acceleration']} "
        f"update_rate={update_rate}Hz",
        flush=True,
    )

    try:
        while True:
            elapsed = time.monotonic() - start_time
            z = config["z_initial"] + config["initial_speed"] * elapsed + 0.5 * config["acceleration"] * elapsed * elapsed
            set_target_pose(config, z)
            time.sleep(dt)
    except KeyboardInterrupt:
        print("[dynamic_target] stopped", flush=True)
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
