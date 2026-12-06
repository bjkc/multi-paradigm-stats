from collections import Counter

class StatisticsCalculator:
    def __init__(self, data):
        # Encapsulating the integer list as an object attribute
        self.data = data

    def calculate_mean(self):
        return sum(self.data) / len(self.data)

    def calculate_median(self):
        sorted_data = sorted(self.data)
        n = len(sorted_data)
        mid = n // 2
        if n % 2 == 0:
            return (sorted_data[mid - 1] + sorted_data[mid]) / 2.0
        else:
            return sorted_data[mid]

    def calculate_mode(self):
        counts = Counter(self.data)
        max_count = max(counts.values())
        modes = [k for k, v in counts.items() if v == max_count]
        # Returning the first mode if multiple exist
        return modes[0] 

if __name__ == "__main__":
    # Instantiating the calculator object
    dataset = [4, 1, 2, 2, 3, 5, 2, 4]
    calc = StatisticsCalculator(dataset)
    
    print(f"Data: {dataset}")
    print(f"Mean: {calc.calculate_mean():.2f}")
    print(f"Median: {calc.calculate_median():.2f}")
    print(f"Mode: {calc.calculate_mode()}")
