all: os.img

os.img:
	nasm -f bin boot.asm -o boot.bin
	nasm -f bin kernel.asm -o kernel.bin
	cat boot.bin kernel.bin > os.img

run:
	qemu-system-i386 -drive format=raw,file=os.img
