
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2792.01 | 0.177085 | 3676.32ms | 108313 | 2560 | 1.09883e+07 | 36996.7 | 0.15513 | 0.886082 | 1(Win) | true |
| Jsonifier (two-stage) | 2477.52 | 0.177633 | 4162.4ms | 108313 | 320 | 1.7552e+06 | 41693 | 0.196115 | 0.998671 | 2(Loss) | true |
| Glaze | 1640.7 | 0.797948 | 6227.59ms | 108313 | 40 | 1.00951e+07 | 62958 | 0.124755 | 1.50839 | 3(Loss) | true |
| simdjson (ondemand) | 657.863 | 0.0398554 | 8275.36ms | 108313 | 1280 | 5.01273e+06 | 157016 | 0.0447981 | 3.7629 | 4(Loss) | true |
