
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1057.49 | 0.313135 | 5797.77ms | 124597 | 1280 | 1.58466e+08 | 112365 | 0.481563 | 2.34058 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1018.47 | 0.401497 | 6334.3ms | 124597 | 320 | 7.0215e+07 | 116670 | 0.493392 | 2.43018 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1016.56 | 0.235531 | 6009.16ms | 124597 | 1280 | 9.70189e+07 | 116889 | 0.169411 | 2.43477 | 2(Tie) | true |
| Jsonifier (two-stage) | 960.291 | 0.197519 | 6244.35ms | 124597 | 2560 | 1.52921e+08 | 123738 | 0.00757589 | 2.57756 | 4(Loss) | true |
