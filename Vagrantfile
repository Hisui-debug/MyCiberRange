# -*- mode: ruby -*-
# vi: set ft=ruby :

Vagrant.configure("2") do |config|
  config.vm.box_check_update = false

  # ============================================================================
  # 1. MÁQUINA WINDOWS (Se levanta primero para tener WinRM listo)
  # ============================================================================
  config.vm.define "windows" do |win|
    # Cambiamos a una caja con soporte verificado para VMware
    win.vm.box = "stromweld/windows-2022" 
    win.vm.hostname = "cyberrange-win"
    win.vm.communicator = "winrm"
    win.winrm.username = "vagrant"
    win.winrm.password = "vagrant"
    win.winrm.timeout = 1800 

    win.vm.network "private_network", ip: "192.168.56.11"
    win.vm.synced_folder ".", "/vagrant", disabled: true

    # VirtualBox (Profesor) - Usamos la misma caja si soporta ambos proveedores
    win.vm.provider "virtualbox" do |vb, override|
      override.vm.box = "stromweld/windows-2022" 
      vb.name = "CyberRange-Windows"
      vb.memory = "4096"
      vb.cpus = 2
    end

    # VMware (Tu PC)
    win.vm.provider "vmware_desktop" do |vmw, override|
      override.vm.box = "stromweld/windows-2022"
      vmw.vmx["displayName"] = "CyberRange-Windows"
      vmw.vmx["memsize"] = "4096"
      vmw.vmx["numvcpus"] = "2"
    end

    # Habilita WinRM Basic/Unencrypted para que Ansible conecte
    win.vm.provision "shell", inline: <<-POWERSHELL
      Set-NetConnectionProfile -NetworkCategory Private -ErrorAction SilentlyContinue
      winrm set winrm/config/service '@{AllowUnencrypted="true"}'
      winrm set winrm/config/service/auth '@{Basic="true"}'
      New-NetFirewallRule -DisplayName "WinRM HTTP Ansible" -Direction Inbound -LocalPort 5985 -Protocol TCP -Action Allow -ErrorAction SilentlyContinue
    POWERSHELL
  end

  # ============================================================================
  # 2. MÁQUINA LINUX (Objetivo Linux + Nodo de Control Ansible)
  # ============================================================================
  config.vm.define "linux" do |lin|
    lin.vm.hostname = "cyberrange-linux"
    lin.vm.network "private_network", ip: "192.168.56.10"
    lin.vm.synced_folder ".", "/vagrant"

    # VirtualBox (Profesor)
    lin.vm.provider "virtualbox" do |vb, override|
      override.vm.box = "bento/debian-12"
      vb.name = "CyberRange-Linux"
      vb.memory = "2048"
      vb.cpus = 2
      # vb.customize ["modifyvm", :id, "--usb", "on", "--usbehci", "on"]
    end

    # VMware (Tu PC)
    lin.vm.provider "vmware_desktop" do |vmw, override|
      override.vm.box = "bento/debian-12"
      vmw.vmx["displayName"] = "CyberRange-Linux"
      vmw.vmx["memsize"] = "2048"
      vmw.vmx["numvcpus"] = "2"
      vmw.vmx["usb.present"] = "TRUE"
      vmw.vmx["ehci.present"] = "TRUE"
    end

    # Instala Ansible, el conector WinRM y las colecciones necesarias
    lin.vm.provision "shell", inline: <<-SHELL
      export DEBIAN_FRONTEND=noninteractive
      apt-get update -qq
      apt-get install -y -qq ansible python3-winrm sshpass
      ansible-galaxy collection install ansible.windows community.general community.docker --force
      
      # Asegurar que la carpeta home de vagrant existe y tiene permisos
      mkdir -p /home/vagrant
      chown vagrant:vagrant /home/vagrant
    SHELL

    # Ejecuta el playbook maestro desde la propia VM Linux
    lin.vm.provision "ansible_local" do |ansible|
      ansible.install = false
      ansible.inventory_path = "/vagrant/ansible/inventory.ini"
      ansible.playbook = "/vagrant/ansible/site.yml"
    end
  end
end