#!/usr/bin/env python3

from pcbnew import *
import pcbnew
import os
import shutil

layers = {
    pcbnew.F_Cu: "F_Cu",
    pcbnew.B_Cu: "B_Cu",
    pcbnew.F_Paste: "F_Paste",
    pcbnew.B_Paste: "B_Paste",
    pcbnew.F_SilkS: "F_Silkscreen",
    pcbnew.B_SilkS: "B_Silkscreen",
    pcbnew.F_Mask: "F_Mask",
    pcbnew.B_Mask: "B_Mask",
    pcbnew.Edge_Cuts: "Edge_Cuts",
    pcbnew.Margin: "Margin"
}

# if there is no pcb directory in the current project, the project is malformed
if os.path.exists("pcb") == False or os.path.isdir("pcb") == False:
    print("pcb directory not found")
    exit(1)

files = os.listdir("pcb")

file_name = ""

for file in files:
    if file.endswith(".kicad_pcb"):
        board = pcbnew.LoadBoard("pcb/"+file)
        file_name = file.split(".")[0]
        break

if file_name == "":
    print("could not find kicad pcb file")
    exit(1)

pc = pcbnew.PLOT_CONTROLLER(board)
wr = pcbnew.GERBER_WRITER(board)

po = pc.GetPlotOptions()
po.SetOutputDirectory("gerber")
po.SetPlotFrameRef(False)

# dt.
# create gerber output directory if it doesn't exist. If it does, ensure it's
# actually a directory
if os.path.exists("pcb/gerber") == False or os.path.isdir("pcb/gerber") == False:
    shutil.rmtree("pcb/gerber")
    os.mkdir("pcb/gerber")

for layer_code,layer_name in layers.items():
    # Set current layer
    pc.SetLayer(layer_code)
    
    # Plot single layer to file
    pc.OpenPlotfile(layer_name, pcbnew.PLOT_FORMAT_GERBER)
    print("Plotting to " + pc.GetPlotFileName())
    pc.PlotLayer()
    pc.ClosePlot()

wr.CreateDrillandMapFilesSet("pcb/gerber", True, False)
file_name = file.split(".")[0]
print(f"Plotting to {file_name}-PTH-drl.gbr")
print(f"Plotting to {file_name}-NPTH-drl.gbr")