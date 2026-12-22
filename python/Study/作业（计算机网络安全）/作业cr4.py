def rc4_crypt(data: bytes, key: bytes) -> bytes:

    if not key:
        raise ValueError("密钥不能为空")

    # 初始化 S 盒
    s_box = list(range(256))
    j = 0

    # KSA：密钥调度算法
    for i in range(256):
        j = (j + s_box[i] + key[i % len(key)]) % 256
        s_box[i], s_box[j] = s_box[j], s_box[i]

    i = 0
    j = 0
    result = bytearray()

    for byte in data:
        i = (i + 1) % 256
        j = (j + s_box[i]) % 256

        s_box[i], s_box[j] = s_box[j], s_box[i]

        # 生成密钥流字节
        t = (s_box[i] + s_box[j]) % 256
        key_stream_byte = s_box[t]

        # 明文/密文与密钥流进行异或
        result.append(byte ^ key_stream_byte)

    return bytes(result)


def main():
    plaintext = "计科242 19224209 苏子恒"
    key = "class2026"

    plaintext_bytes = plaintext.encode("utf-8")
    key_bytes = key.encode("utf-8")

    # RC4 加密
    ciphertext = rc4_crypt(plaintext_bytes, key_bytes)

    # RC4 解密
    decrypted_bytes = rc4_crypt(ciphertext, key_bytes)
    decrypted_text = decrypted_bytes.decode("utf-8")

    print("明文：", plaintext)
    print("密钥：", key)
    print("密文（十六进制）：", ciphertext.hex())
    print("密文（Base64）：", __import__("base64").b64encode(ciphertext).decode("ascii"))
    print("解密结果：", decrypted_text)

    if decrypted_text == plaintext:
        print("加密和解密成功")
    else:
        print("失败")


if __name__ == "__main__":
    main()