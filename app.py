
from flask import Flask, render_template, request, jsonify
import subprocess
import os

app = Flask(__name__)

# Route to serve the frontend
@app.route('/')
def index():
    return render_template('index.html')

# Route to handle code compilation
@app.route('/compile', methods=['POST'])
def compile_code():
    data = request.json
    c_code = data.get('code', '')

    # Save the code to input.c
    input_file = "input.c"
    with open(input_file, "w") as f:
        f.write(c_code)

    # Run the compiled C compiler
    # Assuming the compiler executable is named compiler.exe on Windows
    try:
        # Run the command: compiler.exe input.c
        # subprocess.run returns stdout and stderr
        result = subprocess.run(['./compiler.exe', input_file], capture_output=True, text=True)
        
        output = result.stdout
        if result.stderr:
            output += "\n--- ERRORS ---\n" + result.stderr
            
        return jsonify({'output': output})
    except Exception as e:
        return jsonify({'output': f"Error running compiler: {str(e)}"})

if __name__ == '__main__':
    # Ensure directories exist
    if not os.path.exists('input'):
        os.makedirs('input')
    if not os.path.exists('output'):
        os.makedirs('output')
    if not os.path.exists('templates'):
        os.makedirs('templates')
        
    app.run(debug=True, port=5000)
