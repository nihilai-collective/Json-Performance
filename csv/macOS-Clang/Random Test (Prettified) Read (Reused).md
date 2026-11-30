
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1967.59 | 0.372676 | 5697.85ms | 728486 | 640 | 1.10819e+09 | 353091 | 0.42261 | 1(Win) | true |
| Jsonifier (two-stage) | 1717.21 | 0.434665 | 6284.74ms | 728486 | 640 | 1.97917e+09 | 404573 | 0.170395 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1128.34 | 0.0649985 | 8898.47ms | 728486 | 320 | 5.12532e+07 | 615719 | 0.171065 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1117.71 | 1.309 | 8536.92ms | 728486 | 40 | 2.64804e+09 | 621572 | 1.33453 | 3(Tie) | true |
