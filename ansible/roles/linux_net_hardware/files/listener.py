import socket
# Script que simula la recepción de datos de un hardware vulnerable
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(('0.0.0.0', 9999))
s.listen(1)
print("Esperando conexión del prototipo hardware...")
conn, addr = s.accept()
print(f"Conectado desde {addr}")
conn.send(b"Hardware autenticado. Envia comandos:\n")
while True:
    data = conn.recv(1024)
    if not data: break
    conn.send(b"Ejecutado: " + data)