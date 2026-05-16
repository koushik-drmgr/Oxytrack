from sklearn.ensemble import RandomForestRegressor 
from sklearn.model_selection import train_test_split 
from sklearn.preprocessing import StandardScaler 
import numpy as np
import joblib

class OxygenPredictor: 
    def __init__(self):
        self.model = RandomForestRegressor(n_estimators=100, random_state=42) 
        self.scaler = StandardScaler()
        self.is_trained = False

    def generate_data(self, n_samples=5000): 
        np.random.seed(42)
        pH = np.random.uniform(6.0, 8.5, n_samples) 
        temp = np.random.uniform(20, 35, n_samples) 
        turbidity = np.random.uniform(0, 100, n_samples)
        do = (8.5 - 0.2*temp + 0.5*pH - 0.01*turbidity + np.random.normal(0,0.3,n_samples)) 
        X = np.column_stack([pH, temp, turbidity])
        return X, np.clip(do, 0.5, 12.0)

    def train_model(self):
        X, y = self.generate_data()
        X_scaled = self.scaler.fit_transform(X)
        X_train, X_test, y_train, y_test = train_test_split(X_scaled, y, test_size=0.2) 
        self.model.fit(X_train, y_train)
        self.is_trained = True
        score = self.model.score(X_test, y_test) 
        print(f"Model trained. R² Score: {score:.3f}") 
        return score

    def predict_oxygen(self, pH, temp, turbidity): 
        if not self.is_trained: 
            self.train_model() 
        features = np.array([[pH, temp, turbidity]])
        features_scaled = self.scaler.transform(features) 
        prediction = self.model.predict(features_scaled)[0] 
        return max(0.5, min(12.0, prediction))

    def recommend_species(self, oxygen):
        if oxygen >= 5.0: 
            return "Ideal: Tilapia, Rohu, Shrimp", "optimal" 
        elif oxygen >= 3.0: 
            return "Suitable: Catfish, Carp", "warning" 
        else: 
            return "CRITICAL: Aerate Now!", "critical"

    def save_model(self, filename):
        joblib.dump({'model': self.model, 'scaler': self.scaler}, filename)

    def load_model(self, filename): 
        data = joblib.load(filename)
        self.model, self.scaler = data['model'], data['scaler'] 
        self.is_trained = True
