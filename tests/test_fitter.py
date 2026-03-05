import subprocess
import os

print('Run dataset generation')
subprocess.run(['python3', 'data/generate_dataset.py', '--n', '5'])
print('OK')
