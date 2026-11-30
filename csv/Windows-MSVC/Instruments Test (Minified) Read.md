
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1435.28 | 0.507372 | 7357.95ms | 108313 | 80 | 1.06667e+07 | 71968.8 | 0.247756 | 1.72391 | 1(Win) | true |
| Jsonifier (two-stage) | 1054.95 | 0.125955 | 5015.76ms | 108313 | 1280 | 1.94685e+07 | 97914.7 | 0.163141 | 2.34611 | 2(Loss) | true |
| Glaze | 965.68 | 0.190457 | 5611.04ms | 108313 | 640 | 2.65625e+07 | 106966 | 0.231477 | 2.56304 | 3(Loss) | true |
| simdjson (ondemand) | 763.373 | 0.220904 | 7079.18ms | 108313 | 640 | 5.71842e+07 | 135314 | 0.832265 | 3.24239 | 4(Loss) | true |
