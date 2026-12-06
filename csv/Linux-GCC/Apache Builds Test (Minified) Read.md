
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1818.18 | 0.058262 | 5105.52ms | 94653 | 2560 | 2.14193e+06 | 49647.4 | 0.0274463 | 1.36099 | 1(Win) | true |
| Jsonifier (two-stage) | 1709.24 | 0.0757931 | 5332.66ms | 94653 | 1280 | 2.05083e+06 | 52811.7 | 0.0303188 | 1.44776 | 2(Loss) | true |
| simdjson (reflection) | 1483.29 | 0.0806498 | 6179ms | 94653 | 1280 | 3.08341e+06 | 60856.6 | 0.146963 | 1.66843 | 3(Loss) | true |
| simdjson (ondemand) | 1370.07 | 0.0562682 | 6720.1ms | 94653 | 2560 | 3.51844e+06 | 65885.8 | 0.107345 | 1.80637 | 4(Loss) | true |
| Glaze | 1300.92 | 0.158691 | 6982.63ms | 94653 | 160 | 1.93996e+06 | 69388.1 | 0.171295 | 1.90242 | 5(Loss) | true |
