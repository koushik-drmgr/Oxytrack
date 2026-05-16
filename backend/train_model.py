from ai_model import OxygenPredictor

def main():
    print("Training OxyTrack AI Model...") 
    predictor = OxygenPredictor()
    accuracy = predictor.train_model()
    predictor.save_model('trained_model.joblib') 
    print(f"Model saved successfully with R²: {accuracy:.3f}")

if __name__ == '__main__': 
    main()
