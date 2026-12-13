#!/usr/bin/env python3
"""Run Snowwalk without Codex: python snowwalk.py --help."""
import argparse
import json
from pathlib import Path
from subprocess import CalledProcessError
from portable.planner import PRESETS, commons, make_scene
from portable.scene import DEMO, validate
from portable.render import encode

def main():
    p=argparse.ArgumentParser(description="Render a labeled, simulated snow walk from a validated 3D scene.")
    source=p.add_mutually_exclusive_group(required=True)
    source.add_argument("--demo",action="store_true",help="offline example")
    source.add_argument("--scene",type=Path,help="render a local scene JSON offline")
    source.add_argument("--place",help="public place or landmark: search Wikimedia Commons")
    source.add_argument("--photo",action="append",help="reference image; repeat for several angles")
    p.add_argument("--provider",choices=PRESETS,help="model provider for photo/place")
    p.add_argument("--model")
    p.add_argument("--base-url",help="OpenAI-compatible endpoint override (without /chat/completions)")
    p.add_argument("--notes",default="",help="route or landmark notes")
    p.add_argument("--text-only",action="store_true",help="use text evidence only; --photo still requires vision")
    p.add_argument("--allow-image-api",action="store_true",help="allow sending reference images/data to the selected model API")
    p.add_argument("--plan-only",action="store_true",help="save JSON and source list without rendering")
    p.add_argument("--output",type=Path,default=Path("renders/snowwalk.mp4"))
    p.add_argument("--seconds",type=int,choices=range(1,31),default=16,metavar="1..30")
    p.add_argument("--fps",type=int,choices=[15,24,30],default=30)
    p.add_argument("--width",type=int,choices=[360,540,720,1080],default=540)
    p.add_argument("--ffmpeg",default="ffmpeg")
    args=p.parse_args()
    if len(args.photo or [])>4: p.error("Supply no more than four reference images.")
    if args.photo and (not args.allow_image_api or args.text_only):
        p.error("--photo needs a vision model and --allow-image-api (photos leave your device).")
    if (args.place or args.photo) and not args.provider:
        p.error("--place and --photo require --provider; use --demo to run without an API.")
    try:
        evidence=[]
        if args.demo: scene=validate(DEMO)
        elif args.scene: scene=validate(json.loads(args.scene.read_text(encoding="utf-8")))
        else:
            if args.place:
                evidence=commons(args.place)
                if not evidence and not args.notes:
                    raise ValueError("No usable Commons candidates; try the exact landmark name or contribute --photo / --notes.")
            scene=make_scene(args.provider,args.model,args.base_url,args.place,args.photo or [],args.notes,evidence,
                             args.allow_image_api and not args.text_only)
        args.output.parent.mkdir(parents=True,exist_ok=True)
        scene_path=args.output.with_suffix(".scene.json")
        scene_path.write_text(json.dumps(scene,ensure_ascii=False,indent=2)+"\n",encoding="utf-8")
        if args.place:
            args.output.with_suffix(".sources.json").write_text(json.dumps(evidence,ensure_ascii=False,indent=2)+"\n",encoding="utf-8")
        print("Scene:",scene_path,flush=True)
        if not args.plan_only:
            encode(scene,args.output,args.seconds,args.fps,args.width,args.ffmpeg)
            print("Rendered and decoded:",args.output)
    except (ValueError, OSError, CalledProcessError) as e:
        p.exit(1,f"Snowwalk: {e}\n")

if __name__=="__main__": main()
