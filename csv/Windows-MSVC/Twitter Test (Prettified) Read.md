
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1555.06 | 0.594691 | 10031.1ms | 631514 | 640 | 3.39495e+09 | 387289 | 3.22624 | 1.59183 | -(Win) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 1291.66 | 0.677396 | 5951.53ms | 631514 | 320 | 3.19229e+09 | 466266 | 1.03455 | 1.91654 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1280.72 | 0.692726 | 6068.39ms | 631514 | 640 | 6.79139e+09 | 470249 | 0.705839 | 1.93285 | 2(Tie) | true |
| simdjson (ondemand) | 1228.47 | 0.886383 | 6342.39ms | 631514 | 160 | 3.02136e+09 | 490252 | 0.182125 | 2.01518 | 4(Loss) | true |
