from flask import Flask, request, jsonify 
from ai_model import OxygenPredictor

app = Flask(__name__) 
predictor = OxygenPredictor()

@app.route('/predict', methods=['POST']) 
def predict():
    try:
        data = request.json
        pH = float(data['ph'])
        temp = float(data['temperature'])
        turbidity = float(data['turbidity'])
        
        # Validate inputs
        if not (0 <= pH <= 14 and -10 <= temp <= 60 and 0 <= turbidity <= 1000): 
            return jsonify({'error': 'Invalid parameters'}), 400
            
        predicted_do = predictor.predict_oxygen(pH, temp, turbidity) 
        recommendation, status = predictor.recommend_species(predicted_do)
        
        return jsonify({
            'predicted_do': round(predicted_do, 2), 
            'recommendation': recommendation, 
            'status': status
        })
    except Exception as e:
        return jsonify({'error': str(e)}), 500

if __name__ == '__main__': 
    app.run(host='0.0.0.0', port=5000)
