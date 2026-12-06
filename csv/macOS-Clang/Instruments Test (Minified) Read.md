
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2201.17 | 0.616052 | 4654.24ms | 108313 | 320 | 2.67449e+07 | 46927.6 | 0.802719 | 1(Win) | true |
| Glaze | 1541.02 | 0.0585235 | 7029.18ms | 108313 | 2560 | 3.93957e+06 | 67030.7 | 0.121117 | 2(Loss) | true |
| Jsonifier (two-stage) | 1470.51 | 0.177985 | 7036.07ms | 108313 | 4890 | 7.64364e+07 | 70244.5 | 0.866485 | 3(Loss) | true |
| simdjson (ondemand) | 642.546 | 0.15467 | 8232.45ms | 108313 | 1280 | 7.91363e+07 | 160759 | 0.0708197 | 4(Loss) | true |
