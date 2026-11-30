
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1487.58 | 0.516211 | 5205.53ms | 5373214 | 40 | 1.2648e+10 | 3.44472e+06 | 0.0375313 | 2.04299 | 1(Win) | true |
| Jsonifier (two-stage) | 1459.89 | 0.708164 | 5230.68ms | 5373214 | 30 | 1.85362e+10 | 3.51007e+06 | 0.0462266 | 2.08164 | 2(Loss) | true |
| simdjson (ondemand) | 1006.47 | 0.204513 | 7654.54ms | 5373214 | 80 | 8.6737e+09 | 5.09138e+06 | 0.0614633 | 3.01978 | 3(Loss) | true |
| Glaze | 893.445 | 0.242715 | 8607.53ms | 5373214 | 80 | 1.5503e+10 | 5.73543e+06 | 0.258834 | 3.40174 | 4(Loss) | true |
