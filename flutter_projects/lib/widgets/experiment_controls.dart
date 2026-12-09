
import 'package:flutter/material.dart';

class ExperimentControls extends StatelessWidget {
  final bool isConfigured;
  final bool isRunning;
  final bool isLoading;
  final VoidCallback onStart;
  final VoidCallback onStop;

  const ExperimentControls({
    super.key,
    required this.isConfigured,
    required this.isRunning,
    required this.isLoading,
    required this.onStart,
    required this.onStop,
  });

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: [
        _buildTitle(context, "EXPERIMENT CONTROLS"),
        const SizedBox(height: 10),
        Row(
          children: [
            Expanded(
              child: ElevatedButton(
                onPressed: (!isConfigured || isRunning || isLoading)
                    ? null
                    : onStart,
                child: const Text("Start Attack"),
              ),
            ),
            const SizedBox(width: 10),
            Expanded(
              child: ElevatedButton(
                onPressed: (!isRunning || isLoading)
                    ? null
                    : onStop,
                child: const Text("Stop Attack"),
              ),
            ),
          ],
        ),
      ],
    );
  }

  Widget _buildTitle(BuildContext context, String title) {
    return Text(
      title,
      style: TextStyle(
        fontSize: 12,
        fontWeight: FontWeight.bold,
        letterSpacing: 1.2,
        color: Theme.of(context).colorScheme.secondary,
      ),
    );
  }
}
