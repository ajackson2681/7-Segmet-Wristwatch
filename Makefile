pcb/gerber/pcb.zip: pcb/watch.kicad_pcb
	utils/generate-gerber.py
	zip -j pcb/gerber/pcb.zip pcb/gerber/*