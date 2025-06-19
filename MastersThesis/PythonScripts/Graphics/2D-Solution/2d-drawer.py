import numpy as np
import matplotlib.pyplot as plt

# Read data from source.txt
try:
    # Skip the first line (header) when reading the data
    data = np.loadtxt('source.txt', skiprows=1)
    
    # Extract time and field measurements
    time = data[:, 0]  # First column - time in seconds
    field1 = data[:, 1]  # Second column - field intensity at receiver 1
    field2 = data[:, 2]  # Third column - field intensity at receiver 2
    field3 = data[:, 3]  # Fourth column - field intensity at receiver 3
    field4 = data[:, 4]  # Fifth column - field intensity at receiver 4
    field5 = data[:, 5]  # Fifth column - field intensity at receiver 4
    field6 = data[:, 6]  # Fifth column - field intensity at receiver 4
    field7 = data[:, 7]  # Fifth column - field intensity at receiver 4
    field8 = data[:, 8]  # Fifth column - field intensity at receiver 4
    field9 = data[:, 9]  # Fifth column - field intensity at receiver 4
    
    # Create the plot
    plt.figure(figsize=(12, 6))
    plt.plot(time, field1, label='Receiver 1', linewidth=1)
    plt.plot(time, field2, label='Receiver 2', linewidth=1)
    plt.plot(time, field3, label='Receiver 3', linewidth=1)
    plt.plot(time, field4, label='Receiver 4', linewidth=1)
    plt.plot(time, field5, label='Receiver 5', linewidth=1)
    plt.plot(time, field6, label='Receiver 6', linewidth=1)
    plt.plot(time, field7, label='Receiver 7', linewidth=1)
    plt.plot(time, field8, label='Receiver 8', linewidth=1)
    plt.plot(time, field9, label='Receiver 9', linewidth=1)
    
    # Set logarithmic scale for both axes
    plt.xscale('log')
    plt.yscale('log')
    
    # Customize the plot
    plt.title('Electromagnetic Field Intensity Over Time (Log Scale)')
    plt.xlabel('Time (seconds)')
    plt.ylabel('Field Intensity')
    plt.legend()
    
    # Save the plot
    plt.savefig('field_intensity_plot.png')
    plt.close()
    
    print("Plot has been successfully created and saved as 'field_intensity_plot.png'")
    
except FileNotFoundError:
    print("Error: source.txt file not found!")
except Exception as e:
    print(f"An error occurred: {str(e)}")
