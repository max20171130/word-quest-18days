#!/usr/bin/env python3
"""把仓库根目录的 aircon.html 打包进固件 (web_ui.h)。

修改过 aircon.html 后，在 aircon-firmware/ 目录运行:
    python3 make_web_ui.py
然后重新编译烧录固件即可。
"""
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / "aircon.html"
DST = HERE / "web_ui.h"

html = SRC.read_text(encoding="utf-8")
if ")rawui(" in html:
    raise SystemExit("aircon.html 中不能包含 )rawui( 字样，请修改后重试")

DST.write_text(
    "// 本文件由 make_web_ui.py 从 ../aircon.html 自动生成，请勿手改\n"
    "#pragma once\n"
    "#include <pgmspace.h>\n\n"
    'static const char WEB_UI[] PROGMEM = R"rawui(' + html + ')rawui";\n',
    encoding="utf-8",
)
print(f"已生成 {DST.name}（{DST.stat().st_size} 字节）")
