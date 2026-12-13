# -*- mode: ruby -*-
# vi: set ft=ruby :

Vagrant.configure("2") do |config|
  config.vm.box_check_update = false

  # ============================================================================
  # 1. MÁQUINA WINDOWS
  # ============================================================================
  config.vm.define "windows" do |win|
    # Usamos una caja versátil que funciona bien en VirtualBox y VMware
    win.vm.box = "StefanScherer/windows_2022"
    win.vm.hostname = "cyberrange-win"
    win.vm.communicator = "winrm"
    win.winrm.username = "vagrant"
    win.winrm.password = "vagrant"
    win.winrm.timeout = 1800 

    win.vm.network "private_network", ip: "192.168.56.11"
    win.vm.synced_folder ".", "/vagrant", disabled: true

    # Configuración para VirtualBox (Compañero/Profesor)
    win.vm.provider "virtualbox" do |vb|
      vb.name = "CyberRange-Windows"
      vb.memory = "4096"
      vb.cpus = 2
    end

    # Configuración para VMware (Tu PC)
    win.vm.provider "vmware_desktop" do |vmw|
      vmw.vmx["displayName"] = "CyberRange-Windows"
      vmw.vmx["memsize"] = "4096"
      vmw.vmx["numvcpus"] = "2"
    end

    # Configuración de WinRM para que Ansible pueda entrar
    win.vm.provision "shell", inline: <<-POWERSHELL
      Set-NetConnectionProfile -NetworkCategory Private -ErrorAction SilentlyContinue
      winrm set winrm/config/service '@{AllowUnencrypted="true"}'
      winrm set winrm/config/service/auth '@{Basic="true"}'
      New-NetFirewallRule -DisplayName "WinRM HTTP Ansible" -Direction Inbound -LocalPort 5985 -Protocol TCP -Action Allow -ErrorAction SilentlyContinue
    POWERSHELL
  end

  # ============================================================================
  # 2. MÁQUINA LINUX (Nodo de Control)
  # ============================================================================
  config.vm.define "linux" do |lin|
    lin.vm.box = "bento/debian-12"
    lin.vm.hostname = "cyberrange-linux"
    lin.vm.network "private_network", ip: "192.168.56.10"
    lin.vm.synced_folder ".", "/vagrant"

    # Configuración para VirtualBox
    lin.vm.provider "virtualbox" do |vb|
      vb.name = "CyberRange-Linux"
      vb.memory = "2048"
      vb.cpus = 2
    end

    # Configuración para VMware
    lin.vm.provider "vmware_desktop" do |vmw|
      vmw.vmx["displayName"] = "CyberRange-Linux"
      vmw.vmx["memsize"] = "2048"
      vmw.vmx["numvcpus"] = "2"
    end

    # Instalación de Ansible y dependencias DENTRO de la VM Linux
lin.vm.provision "shell", inline: <<-SHELL
  export DEBIAN_FRONTEND=noninteractive
  apt-get update -qq
  apt-get install -y -qq ca-certificates curl gnupg
  install -m 0755 -d /etc/apt/keyrings
  curl -fsSL https://download.docker.com/linux/debian/gpg -o /etc/apt/keyrings/docker.asc
  chmod a+r /etc/apt/keyrings/docker.asc
  echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] https://download.docker.com/linux/debian $(. /etc/os-release && echo "$VERSION_CODENAME") stable" | tee /etc/apt/sources.list.d/docker.list > /dev/null
  apt-get update -qq
  apt-get install -y -qq ansible python3-winrm sshpass
  ansible-galaxy collection install ansible.windows community.general community.docker --force
SHELL

    # Ejecución del playbook maestro
    lin.vm.provision "ansible_local" do |ansible|
      ansible.install = false
      ansible.inventory_path = "/vagrant/ansible/inventory.ini"
      ansible.playbook = "/vagrant/ansible/site.yml"
      ansible.limit = "all"
    end
  end
end
