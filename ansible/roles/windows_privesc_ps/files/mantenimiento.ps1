# Script que se ejecuta como SYSTEM
# Si un usuario estándar lo modifica, puede ejecutar comandos como SYSTEM
Write-Host "Ejecutando mantenimiento..."
# Ejemplo de comando malicioso que un atacante podría inyectar:
# net user hacker P@ssw0rd /add
# net localgroup Administrators hacker /add