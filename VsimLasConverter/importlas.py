import laspy

# Angi filnavn
input_file = '32-1-503-131-50_1.laz'           # Din LAZ-fil
output_file = 'lasdata_1.txt'   # Utdatafil i ASCII-format

# Les LAZ-filen
las = laspy.read(input_file, laz_backend=laspy.LazBackend.Laszip)

# Skriv til ASCII-fil

with open(output_file, 'w') as f:
    #f.write("X Y Z Intensity Classification\n")  # Valgfri overskrift
    for x, y, z in zip(las.x, las.y, las.z):
        f.write(f"{x} {y} {z} \n")

print(f"LAZ-filen '{input_file}' er eksportert til ASCII-format i filen '{output_file}'.")

input_file_2 = '32-1-503-131-50_2.laz'           # Din LAZ-fil
output_file_2 = 'lasdata_2.txt'   # Utdatafil i ASCII-format

# Les LAZ-filen
las_2 = laspy.read(input_file_2, laz_backend=laspy.LazBackend.Laszip)

# Skriv til ASCII-fil

with open(output_file_2, 'w') as f:
    #f.write("X Y Z Intensity Classification\n")  # Valgfri overskrift
    for x, y, z in zip(las_2.x, las_2.y, las_2.z):
        f.write(f"{x} {y} {z} \n")

print(f"LAZ-filen '{input_file_2}' er eksportert til ASCII-format i filen '{output_file_2}'.")

