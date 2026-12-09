
import 'package:flutter/material.dart';

class ConnectionSection extends StatelessWidget {
  final TextEditingController controller;

  const ConnectionSection({
    super.key,
    required this.controller,
  });

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: [
        _buildTitle(context, "CONNECTION"),
        const SizedBox(height: 10),
        TextField(
          controller: controller,
          decoration: InputDecoration(
            labelText: "ESP32 IP Address",
            hintText: "192.168.1.100",
            prefixIcon: const Icon(Icons.wifi),
            border: OutlineInputBorder(
              borderRadius: BorderRadius.circular(10),
            ),
          ),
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
