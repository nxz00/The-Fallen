# Englische Vertonung

22 Dialogabschnitte als Mono-PCM mit 22.050 Hz. Die Tabelle enthält Kennung, Startsample und Länge. Das Spiel benötigt nur die fertigen Audiodateien. F6 schaltet die Stimmen um.

Die Aufnahmen sind synthetisch. Für die spätere Neuberechnung verwendet `Source Code/voices.py` Piper TTS 1.9.2, NumPy und je eine ONNX-Datei samt JSON-Konfiguration in `.tools/voices`. Verwende die Kurzform des Namens, zum Beispiel `joe.onnx` und `joe.onnx.json`. Die Sprachmodelle sind nicht Teil des Repositorys.

Die Modellkarten beschreiben die zugrunde liegenden Datensätze für [Kristin](https://huggingface.co/rhasspy/piper-voices/blob/main/en/en_US/kristin/medium/MODEL_CARD) und [Norman](https://huggingface.co/rhasspy/piper-voices/blob/main/en/en_US/norman/medium/MODEL_CARD) als Public Domain, für [Joe](https://huggingface.co/rhasspy/piper-voices/blob/main/en/en_US/joe/medium/MODEL_CARD) und [Kathleen](https://huggingface.co/rhasspy/piper-voices/blob/main/en/en_US/kathleen/medium/MODEL_CARD) als CC0.
