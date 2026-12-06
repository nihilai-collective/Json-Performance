
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 711.523 | 0.121136 | 628.606ms | 4630 | 4890 | 276336 | 6205.72 | 0.336893 | 1(Win) | true |
| Jsonifier (two-stage) | 614.674 | 0.142399 | 720.323ms | 4630 | 2560 | 267871 | 7183.5 | 0.389904 | 2(Loss) | true |
| simdjson (reflection) | 588.713 | 0.118015 | 767.018ms | 4630 | 4890 | 383121 | 7500.28 | 0.121495 | 3(Loss) | true |
| Glaze | 539.108 | 0.171903 | 833.613ms | 4630 | 1280 | 253738 | 8190.4 | 0.220254 | 4(Loss) | true |
| simdjson (ondemand) | 482.76 | 0.284048 | 959.481ms | 4630 | 320 | 215991 | 9146.4 | 0.0262467 | 5(Loss) | true |
