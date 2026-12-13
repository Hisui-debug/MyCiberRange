Vagrant.configure("2") do |config|
  # --- Definición de las máquinas ---
  config.vm.define "linux_target" do |linux|
    linux.vm.box = "generic/ubuntu2004" # Caja compatible con VMware
    linux.vm.hostname = "linux-target"
    linux.vm.network "private_network", ip: "192.168.56.10"
    
    linux.vm.provider "vmware_desktop" do |v|
      v.vmx["memsize"] = "2048"
      v.vmx["numvcpus"] = "2"
      v.gui = false # Cambia a true si quieres ver la interfaz
    end

    # Aprovisionamiento con Ansible (desde WSL o Ansible local)
    # Si ejecutas Vagrant desde WSL, puedes usar el provisioner "ansible"
    # linux.vm.provision "ansible" do |ansible|
    #   ansible.playbook = "ansible/site.yml"
    #   ansible.groups = { "linux_targets" => ["linux_target"] }
    # end
  end

  config.vm.define "windows_target" do |windows|
    windows.vm.box = "StefanScherer/windows_2019" # Caja compatible con VMware
    windows.vm.hostname = "windows-target"
    windows.vm.network "private_network", ip: "192.168.56.11"
    
    windows.vm.provider "vmware_desktop" do |v|
      v.vmx["memsize"] = "4096"
      v.vmx["numvcpus"] = "2"
      v.gui = true # Recomendado para Windows para ver el arranque
    end

    # Ansible para Windows se ejecuta vía WinRM
    # windows.vm.provision "ansible" do |ansible|
    #   ansible.playbook = "ansible/site.yml"
    #   ansible.groups = { "windows_targets" => ["windows_target"] }
    # end
  end
end