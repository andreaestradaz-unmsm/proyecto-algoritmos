import 'dart:io';

import 'package:eda_music_player/services/cpp_music_repository.dart';
import 'package:flutter_test/flutter_test.dart';

void main() {
  final bridgeName = Platform.isWindows
      ? 'eda_music_bridge.dll'
      : (Platform.isMacOS
            ? 'libeda_music_bridge.dylib'
            : 'libeda_music_bridge.so');
  final bridgeFile = File('../$bridgeName').absolute;
  test(
    'CppMusicRepository guarda altas en el CSV indicado con la ruta local',
    skip: !(Platform.isLinux || Platform.isWindows || Platform.isMacOS) ||
        !bridgeFile.existsSync(),
    () {
      final temporaryDirectory = Directory.systemTemp.createTempSync(
        'eda_music_persistence_',
      );
      final csvFile = File('${temporaryDirectory.path}/biblioteca.csv');
      csvFile.writeAsStringSync('id;titulo;artista;duracion_segundos;genero\n');
      final repository = CppMusicRepository(
        rutaLibreria: bridgeFile.path,
        rutaBibliotecaCsv: csvFile.path,
      );

      try {
        repository.agregarCancionABiblioteca(
          id: 1,
          titulo: 'Canción de prueba',
          artista: 'Artista de prueba',
          duracionSegundos: 120,
          genero: 'Prueba',
          rutaArchivo: '${temporaryDirectory.path}/audio.mp3',
          esArchivoLocal: true,
        );

        final savedCsv = csvFile.readAsStringSync();
        expect(savedCsv, contains('ruta_archivo;portada'));
        expect(savedCsv, contains('${temporaryDirectory.path}/audio.mp3'));
      } finally {
        repository.dispose();
        temporaryDirectory.deleteSync(recursive: true);
      }
    },
  );
}
