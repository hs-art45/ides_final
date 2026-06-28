# ides_final
A document processing system that automates the capture, recognition, and extraction of information from invoices and delivery orders. The system uses image preprocessing, OCR, and AI-based analysis to identify key details. The extracted data is then structured and exported into Excel and JSON for reporting and record keeping. 
The system runs with an Arduino based hardware that automates the action of inserting multiple papers for capturing and extraction. The hardware consists of 2 Infared-ray sensors and 2 sets of rollers with servo motors. When giving signal from graphical user interface, the IR sensor will detect whether there is paper detected by upper IR sensor. If so, it will run the upper roller(servo) until the lower IR sensor detects a paper and the document(paper) will be captured. Then, the paper is eliminated from the system by running the lower roller(servo) until the lower IR sensor detect nothing. Then, the system inspect whether the upper sensor in detected mode, if yes it will run this flow again until there is no paper left after each cycle.
Download and install Ollama gemma 4 by pasting 
irm https://ollama.com/install.ps1 | iex
in Powershell 
or paste link
https://ollama.com/download/windows
in browser to download.

Then install all the require pip by typing
pip install -r requirepip.txt
at terminal
