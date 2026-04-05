import os


def saveContent(content, filepath):
    if not os.path.exists(filepath):
        with open(filepath, 'w', encoding='utf-8') as f:
            f.write(content)
        return filepath
    else:
        base, ext = os.path.splitext(filepath)
        num = 1
        while True:
            new_filepath = f"{base}({num}){ext}"
            if not os.path.exists(new_filepath):
                with open(new_filepath, 'w', encoding='utf-8') as f:
                    f.write(content)
                return new_filepath
            num += 1


def generate(res: str, filepath: str):
    if res == "material":
        content = r"""
texture = ""
shader = "defaultShader"
color = {1, 1, 1, 1}
"""
        saveContent(content, filepath)
