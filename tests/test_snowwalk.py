import copy
import json
import os
from pathlib import Path
import tempfile
from http.server import BaseHTTPRequestHandler, HTTPServer
from threading import Thread
import unittest
from unittest.mock import patch
from PIL import Image
from portable.planner import commons, make_scene
from portable.render import frames
from portable.scene import DEMO, validate, model_json

class SnowwalkTest(unittest.TestCase):
    def test_invalid_data_rejected(self):
        broken=copy.deepcopy(DEMO)
        broken["objects"][0]["pos"]=[float("nan"),0]
        with self.assertRaises(ValueError): validate(broken)
        broken=copy.deepcopy(DEMO);broken["objects"][0]["kind"]="python"
        with self.assertRaises(ValueError): validate(broken)

    def test_code_fence_json(self):
        self.assertEqual(model_json("```json\n"+json.dumps(DEMO)+"\n```"),validate(DEMO))

    def test_frame_shape_and_motion(self):
        seq=list(frames(validate(DEMO),180,320,15,1))
        self.assertEqual(len(seq),15)
        self.assertEqual(seq[0].size,(180,320))
        self.assertNotEqual(seq[0].tobytes(),seq[-1].tobytes())

    def test_photo_and_both_provider_requests(self):
        got=[]
        class Mock(BaseHTTPRequestHandler):
            def log_message(self, *_args): pass
            def do_POST(self):
                got.append((self.path,self.headers.get("Authorization"),json.loads(self.rfile.read(int(self.headers["Content-Length"])))))
                body=json.dumps({"choices":[{"message":{"content":json.dumps(DEMO)}}]}).encode()
                self.send_response(200)
                self.send_header("Content-Type","application/json")
                self.end_headers()
                self.wfile.write(body)
        srv=HTTPServer(("127.0.0.1",0),Mock)
        thread=Thread(target=srv.serve_forever,daemon=True)
        thread.start()
        try:
            with tempfile.TemporaryDirectory() as td, patch.dict(os.environ,{"ARK_API_KEY":"test-ark","DEEPSEEK_API_KEY":"test-deepseek"}):
                f=Path(td)/"photo.png";Image.new("RGB",(64,64)).save(f)
                base=f"http://127.0.0.1:{srv.server_port}/v1"
                for provider, model, key in [("doubao","ep-test","test-ark"),("deepseek",None,"test-deepseek")]:
                    self.assertEqual(make_scene(provider,model,base,None,[f],"",[],True),validate(DEMO))
                    path,auth,body=got[-1]
                    self.assertEqual((path,auth),("/v1/chat/completions","Bearer "+key))
                    self.assertTrue(body["messages"][1]["content"][1]["image_url"]["url"].startswith("data:image/jpeg;base64,"))
                    self.assertEqual(body["model"],model or "deepseek-flash")
        finally:
            srv.shutdown()
            srv.server_close()
            thread.join()

    def test_commons_source_allowlist(self):
        places={"query":{"pages":[
            {"index":2,"title":"wrong","imageinfo":[{"mime":"image/jpeg","thumburl":"https://example.org/x","descriptionurl":"https://commons.wikimedia.org/wiki/File:X"}]},
            {"index":1,"title":"File:Example","imageinfo":[{"mime":"image/jpeg","thumburl":"https://thumb.wikimedia.org/example.jpg?utm_source=a","descriptionurl":"https://commons.wikimedia.org/wiki/File:Example"}]}
        ]}}
        with patch("portable.planner.get_json",return_value=places):
            result=commons("West Lake")
            self.assertEqual([x["title"] for x in result],["File:Example"])
            self.assertEqual(result[0]["thumbnail"],"https://thumb.wikimedia.org/example.jpg")

if __name__=="__main__": unittest.main()
