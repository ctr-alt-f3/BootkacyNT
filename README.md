This is a proof-of-concept Windows Native application for SetupExecute (though it will probably also work with BootExecute and BootExecuteNoPnpSync). It reads a random line from Witkacy’s last drama, "The Shoemakers" (Szewcy), and displays it during the boot sequence using NtDisplayString (you only need to change a single line of code to use NtDrawText instead).
THE CODE IS TERRIBLE. DO NOT READ IT, YOUR EYES WILL BLEED.
It reads the file from C:\Users\ghasdhc\Desktop\szewcy.txt. Yes, this path is hardcoded, so you will have to change it yourself. However, you are absolutely not allowed to use anything other than Witkacy's work - doing so will bring the wrath of the gods down upon you.
The file cannot be smaller than 2 KB, otherwise it will cause an underflow (which perfectly demonstrates how terrible this code is).

USAGE:
- download szewcy.txt from this repo if u know polish (if not, download "The Shoemakers" in ur preferred language as .txt file from torrents or wherever)
- download usun_krótkie.py, run python3 usun_krótkie.py szewcy.txt - it is a python script even a newbord would know what it does, but it written in polish so it might hurt
- then when unnecessary lines are deleted u are free to put the szewcy.txt in ur folder
- remember to change the harcoded path from "C:\Users\ghasdhc\Desktop\szewcy.txt" to "C:\<wherever u put this>\szewcy.txt"  (or however ur .txt file is called)
- in HKLM\SYSTEM\CurrentControlSet\Control\Session Manager add compiled native program path (once again - remember to change hardcoded paths)
- reboot ur system to see effects

Some of the code is written in polish (py script is only in polish), but if u r stubborn enough u don't need to know polish to... whatever u r willing to do w/ this code 
