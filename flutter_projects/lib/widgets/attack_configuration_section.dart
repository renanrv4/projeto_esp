
import 'package:flutter/material.dart';

class AttackConfigurationSection extends StatelessWidget {
  final bool isConfigured;
  final VoidCallback onConfigure;

  const AttackConfigurationSection({
    super.key,
    required this.isConfigured,
    required this.onConfigure,
  });

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: [
        _buildTitle(context, "ATTACK CONFIGURATION"),
        const SizedBox(height: 10),
        Container(
          padding: const EdgeInsets.all(16),
          decoration: BoxDecoration(
            border: Border.all(
              color: Theme.of(context).dividerColor,
            ),
            borderRadius: BorderRadius.circular(12),
          ),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.stretch,
            children: [
              Row(
                mainAxisAlignment: MainAxisAlignment.spaceBetween,
                children: [
                  const Flexible(
                    child: Text(
                      "Sequence Perturbation",
                      style: TextStyle(
                        fontWeight: FontWeight.bold,
                        fontSize: 15,
                      ),
                    ),
                  ),
                  _buildBadge(context),
                ],
              ),
              const SizedBox(height: 15),
              OutlinedButton(
                onPressed: onConfigure,
                child: const Text(
                  "Configure Sequence Perturbation",
                ),
              ),
            ],
          ),
        ),
      ],
    );
  }

  Widget _buildBadge(BuildContext context) {
    final color = isConfigured
        ? Colors.green
        : Theme.of(context).colorScheme.secondary;

    return Container(
      padding: const EdgeInsets.symmetric(
        horizontal: 10,
        vertical: 5,
      ),
      decoration: BoxDecoration(
        color: color.withValues(alpha: 0.12),
        borderRadius: BorderRadius.circular(20),
      ),
      child: Text(
        isConfigured ? "Configured" : "Not configured",
        style: TextStyle(
          fontSize: 11,
          fontWeight: FontWeight.w600,
          color: color,
        ),
      ),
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
