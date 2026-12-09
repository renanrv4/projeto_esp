
import 'package:flutter/material.dart';

import '../models/experiment_config.dart';
import '../models/sequence_perturbation_config.dart';
import '../services/esp32_service.dart';

class SequencePerturbationDialog extends StatefulWidget {
  final Esp32Service esp32Service;

  const SequencePerturbationDialog({
    super.key,
    required this.esp32Service,
  });

  @override
  State<SequencePerturbationDialog> createState() =>
      _SequencePerturbationDialogState();
}

class _SequencePerturbationDialogState
    extends State<SequencePerturbationDialog> {
  final _formKey = GlobalKey<FormState>();

  final experimentIdController = TextEditingController(text: '1');
  final runController = TextEditingController(text: '1');
  final randomSeedController = TextEditingController(text: '12345');
  final durationController = TextEditingController(text: '10000');
  final intervalController = TextEditingController(text: '1000');

  int selectedScenario = 0;
  bool reproducible = true;
  bool isSubmitting = false;
  String? errorMessage;

  final Map<int, String> scenarios = {
    0: 'Service Insertion',
    1: 'Service Repetition',
    2: 'Service Variation',
    3: 'Temporal Disruption',
  };

  @override
  void dispose() {
    experimentIdController.dispose();
    runController.dispose();
    randomSeedController.dispose();
    durationController.dispose();
    intervalController.dispose();
    super.dispose();
  }

  String? _validateInteger(
    String? value, {
    required String fieldName,
    int minimum = 0,
  }) {
    if (value == null || value.trim().isEmpty) {
      return '$fieldName is required';
    }

    final number = int.tryParse(value.trim());

    if (number == null) {
      return '$fieldName must be an integer';
    }

    if (number < minimum) {
      return '$fieldName must be at least $minimum';
    }

    return null;
  }

  Future<void> _submitConfiguration() async {
    if (!_formKey.currentState!.validate()) {
      return;
    }

    setState(() {
      isSubmitting = true;
      errorMessage = null;
    });

    final experiment = ExperimentConfig(
      experimentId: int.parse(experimentIdController.text.trim()),
      run: int.parse(runController.text.trim()),
      randomSeed: int.parse(randomSeedController.text.trim()),
      attackType: 1, // ATTACK_SEQUENCE_PERTURBATION
    );

    final attack = SequencePerturbationConfig(
      scenario: selectedScenario,
      duration: int.parse(durationController.text.trim()),
      interval: int.parse(intervalController.text.trim()),
      reproducible: reproducible,
    );

    try {
      final response =
          await widget.esp32Service.configureSequencePerturbation(
        experiment: experiment,
        attack: attack,
      );

      if (!mounted) return;

      if (response.statusCode == 200) {
        Navigator.of(context).pop(true);
      } else {
        setState(() {
          errorMessage =
              'ESP32 rejected the configuration '
              '(${response.statusCode}): ${response.body}';
        });
      }
    } catch (e) {
      if (!mounted) return;

      setState(() {
        errorMessage = 'Communication error: $e';
      });
    } finally {
      if (mounted) {
        setState(() {
          isSubmitting = false;
        });
      }
    }
  }

  Widget _buildNumberField({
    required String label,
    required TextEditingController controller,
    int minimum = 0,
  }) {
    return TextFormField(
      controller: controller,
      keyboardType: TextInputType.number,
      decoration: InputDecoration(
        labelText: label,
        border: const OutlineInputBorder(),
      ),
      validator: (value) => _validateInteger(
        value,
        fieldName: label,
        minimum: minimum,
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    return AlertDialog(
      title: const Text('Sequence Perturbation Configuration'),
      content: SizedBox(
        width: 450,
        child: SingleChildScrollView(
          child: Form(
            key: _formKey,
            child: Column(
              mainAxisSize: MainAxisSize.min,
              crossAxisAlignment: CrossAxisAlignment.stretch,
              children: [
                const Text(
                  'Experiment Metadata',
                  style: TextStyle(fontWeight: FontWeight.bold),
                ),

                const SizedBox(height: 12),

                _buildNumberField(
                  label: 'Experiment ID',
                  controller: experimentIdController,
                  minimum: 1,
                ),

                const SizedBox(height: 12),

                _buildNumberField(
                  label: 'Run',
                  controller: runController,
                  minimum: 1,
                ),

                const SizedBox(height: 12),

                _buildNumberField(
                  label: 'Random Seed',
                  controller: randomSeedController,
                ),

                const SizedBox(height: 20),

                const Divider(),

                const SizedBox(height: 12),

                const Text(
                  'Attack Parameters',
                  style: TextStyle(fontWeight: FontWeight.bold),
                ),

                const SizedBox(height: 12),

                DropdownButtonFormField<int>(
                  value: selectedScenario,
                  decoration: const InputDecoration(
                    labelText: 'Scenario',
                    border: OutlineInputBorder(),
                  ),
                  items: scenarios.entries.map((entry) {
                    return DropdownMenuItem<int>(
                      value: entry.key,
                      child: Text(entry.value),
                    );
                  }).toList(),
                  onChanged: isSubmitting
                      ? null
                      : (value) {
                          if (value != null) {
                            setState(() {
                              selectedScenario = value;
                            });
                          }
                        },
                ),

                const SizedBox(height: 12),

                _buildNumberField(
                  label: 'Duration (ms)',
                  controller: durationController,
                  minimum: 1,
                ),

                const SizedBox(height: 12),

                _buildNumberField(
                  label: 'Interval (ms)',
                  controller: intervalController,
                  minimum: 1,
                ),

                const SizedBox(height: 12),

                SwitchListTile(
                  contentPadding: EdgeInsets.zero,
                  title: const Text('Reproducible experiment'),
                  subtitle: const Text(
                    'Use the configured random seed.',
                  ),
                  value: reproducible,
                  onChanged: isSubmitting
                      ? null
                      : (value) {
                          setState(() {
                            reproducible = value;
                          });
                        },
                ),

                if (errorMessage != null) ...[
                  const SizedBox(height: 12),
                  Text(
                    errorMessage!,
                    style: const TextStyle(
                      color: Colors.red,
                      fontSize: 13,
                    ),
                  ),
                ],
              ],
            ),
          ),
        ),
      ),
      actions: [
        TextButton(
          onPressed: isSubmitting
              ? null
              : () => Navigator.of(context).pop(false),
          child: const Text('Cancel'),
        ),
        ElevatedButton(
          onPressed: isSubmitting ? null : _submitConfiguration,
          child: isSubmitting
              ? const SizedBox(
                  width: 18,
                  height: 18,
                  child: CircularProgressIndicator(
                    strokeWidth: 2,
                  ),
                )
              : const Text('Configure Experiment'),
        ),
      ],
    );
  }
}
