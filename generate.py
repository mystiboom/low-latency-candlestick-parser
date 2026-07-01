import csv
import random
import time

def generate_data(filename, num_rows):
    print(f"Generating {num_rows} rows of HFT market data...")
    with open(filename, mode='w', newline='') as file:
        writer = csv.writer(file)
        writer.writerow(['Timestamp', 'Open', 'High', 'Low', 'Close', 'Volume'])
        
        timestamp = 1672531200
        current_price = 100.0
        
        for _ in range(num_rows):
            open_price = current_price
            high_price = open_price + random.uniform(0, 2.5)
            low_price = open_price - random.uniform(0, 2.5)
            close_price = random.uniform(low_price, high_price)
            volume = random.randint(1000, 50000)
            
            writer.writerow([timestamp, round(open_price, 2), round(high_price, 2), round(low_price, 2), round(close_price, 2), volume])
            
            timestamp += 60 # 1-minute increments
            current_price = close_price

    print("Done! You now have a massive dataset.")

# Generate 1 million rows
generate_data('data.csv', 1000000)