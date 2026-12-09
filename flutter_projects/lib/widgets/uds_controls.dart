
import 'package:flutter/material.dart';

class UdsControls extends StatelessWidget {
  final bool isRunning;
  final VoidCallback onStart;
  final VoidCallback onStop;
  final VoidCallback onStartFlash;

  const UdsControls({
    super.key,
    required this.isRunning,
    required this.onStart,
    required this.onStop,
    required this.onStartFlash,
  });

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: [
        _buildTitle(context, "UDS CONTROLS"),
        const SizedBox(height: 10),
        Row(
          children: [
            Expanded(
              child: ElevatedButton(
                onPressed: isRunning ? null : onStart,
                child: const Text("Start UDS"),
              ),
            ),
            const SizedBox(width: 8),
            Expanded(
              child: ElevatedButton(
                onPressed: isRunning ? onStop : null,
                child: const Text("Stop UDS"),
              ),
            ),
            const SizedBox(width: 8),
            Expanded(
              child: ElevatedButton(
                onPressed: onStartFlash,
                child: const Text("Start Flash"),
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
