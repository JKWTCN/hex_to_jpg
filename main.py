def save_hex_to_binary(hex_str, filename="output.jpg"):
    if len(hex_str) % 2 != 0:
        hex_str += "f"
    byte_data = bytes.fromhex(hex_str)
    with open(filename, "wb") as f:
        f.write(byte_data)
    print(f"成功！已将 {len(byte_data)} 字节写入 {filename}")

input_file = "111.txt"
output_file = f"{input_file}.jpg"
with open(input_file, "r") as f:
    input_hex = f.read().strip()
# 去除可能存在的空格和换行
input_hex = input_hex.replace(" ", "").replace("\n", "")
save_hex_to_binary(input_hex, output_file)
