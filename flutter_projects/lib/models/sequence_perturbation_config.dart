
class SequencePerturbationConfig {
  final int scenario;
  final int duration;
  final int interval;
  final bool reproducible;

  const SequencePerturbationConfig({
    required this.scenario,
    required this.duration,
    required this.interval,
    required this.reproducible,
  });

  Map<String, dynamic> toJson() {
    return {
      'scenario': scenario,
      'duration': duration,
      'interval': interval,
      'reproducible': reproducible,
    };
  }
}
