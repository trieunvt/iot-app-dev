#include "tiny_ml.h"

// Globals, for the convenience of one-shot setup.
namespace {
    tflite::ErrorReporter *error_reporter = nullptr;
    const tflite::Model *model = nullptr;
    tflite::MicroInterpreter *interpreter = nullptr;
    TfLiteTensor *input = nullptr;
    TfLiteTensor *output = nullptr;
    constexpr int kTensorArenaSize = 8 * 1024; // Adjust size based on your model
    uint8_t tensor_arena[kTensorArenaSize];
}

void setup_tiny_ml() {
    Serial.println("[INFO ] TensorFlow Lite Init ...");

    static tflite::MicroErrorReporter micro_error_reporter;
    error_reporter = &micro_error_reporter;

    model = tflite::GetModel(iot_app_dev_model);
    if (model->version() != TFLITE_SCHEMA_VERSION) {
        error_reporter->Report("[ERROR] Model provided is schema version %d, not equal to supported version %d.",
                               model->version(), TFLITE_SCHEMA_VERSION);
        return;
    }

    static tflite::AllOpsResolver resolver;
    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, kTensorArenaSize, error_reporter);
    interpreter = &static_interpreter;

    TfLiteStatus allocate_status = interpreter->AllocateTensors();
    if (allocate_status != kTfLiteOk) {
        error_reporter->Report("[ERROR] Failed to allocate tensors!");
        return;
    }

    input = interpreter->input(0);
    output = interpreter->output(0);

    Serial.println("[INFO ] Initialized TensorFlow Lite Micro on Yolo UNO.");
}

void tiny_ml_task(void *pvParameters) {
    setup_tiny_ml();
    while (1) {
        // Prepare input data
        input->data.f[0] = (glob_temperature- 10.0) / (98.0 - 10.0);
        input->data.f[1] = (glob_humidity - 5.0) / (100.0 - 5.0);

        // Test normal data
        // input->data.f[0] = (31.2- 10.0) / (98.0 - 10.0);
        // input->data.f[1] = (74.1 - 5.0) / (100.0 - 5.0);
        // Test anomaly data
        // input->data.f[0] = (91.2- 10.0) / (98.0 - 10.0);
        // input->data.f[1] = (9.1 - 5.0) / (100.0 - 5.0);

        // Run inference
        TfLiteStatus invoke_status = interpreter->Invoke();
        if (invoke_status != kTfLiteOk) {
            error_reporter->Report("[ERROR] Failed to invoke!");
            // return;
        }

        // Get and process output
        float result = output->data.f[0];
        Serial.print("Inference result: ");
        Serial.println(result);
        if (result < 0.5) {
            anomaly_status = "Bình thường";
        } else {
            anomaly_status = "Bất thường";
        }
        vTaskDelay(5000);
    }
}
