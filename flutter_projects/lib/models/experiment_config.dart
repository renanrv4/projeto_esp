class ExperimentConfig {
  final int experimentId;
  final int run;
  final int randomSeed;
  final int attackType;

  const ExperimentConfig({
    required this.experimentId,
    required this.run,
    required this.randomSeed,
    required this.attackType,
  });

  Map<String, dynamic> toJson() {
    return {
      'experimentId': experimentId,
      'run': run,
      'randomSeed': randomSeed,
      'attackType': attackType,
    };
  }
}
