# Cyber Range - Proyecto Final

Laboratorio de ciberseguridad automatizado con Vagrant y Ansible.

## Requisitos del Host
- VirtualBox 7.0 o superior.
- Vagrant 2.4 o superior.
- Al menos 6 GB de RAM disponible (2 GB Linux + 4 GB Windows).
- Red local sin conflictos en la subred `192.168.56.0/24` (desactivar Tailscale o VPNs temporalmente).
*(Nota: No se requiere instalar Ansible en el host, ya que el despliegue utiliza `ansible_local` dentro de la VM Linux).*

## Despliegue
1. Clonar el repositorio.
2. Ejecutar `vagrant up`.
3. El aprovisionamiento con Ansible se ejecutará automáticamente en la VM Linux y configurará ambos nodos.

## Direcciones IP y Credenciales de Prueba

**Linux Target:** `192.168.56.10`
- Usuario SSH/Telnet: `juan.perez` / `123456`
- Usuario SSH/Telnet: `maria.gomez` / `admin`
- DVWA (Puerto 8080): `admin` / `password`

**Windows Target:** `192.168.56.11`
- Usuario SMB/WinRM: `user1` / `password123`
- Usuario SMB/WinRM: `user2` / `Password123`
- Administrador local: `vagrant` / `vagrant`
*(Nota: La cuenta `admin` presente en el archivo de credenciales SMB es señuelo/obsoleta).*

## Notas Adicionales
- El despliegue deja los servicios base listos. Los vectores de Telnet, NFS y la app Flask (Puerto 5000) requieren un paso manual de activación documentado en el informe técnico (Sección 5.4).
