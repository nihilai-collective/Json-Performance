
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2467.27 | 0.218034 | 4274.35ms | 108313 | 160 | 1.3332e+06 | 41866.3 | 0.99522 | 1.00279 | 1(Win) | true |
| Jsonifier (two-stage) | 2057.39 | 0.143439 | 5045.43ms | 108313 | 1280 | 6.63857e+06 | 50207 | 0.0283127 | 1.20267 | 2(Loss) | true |
| Glaze | 1599.94 | 0.384604 | 6268.44ms | 108313 | 160 | 9.86511e+06 | 64562 | 0.0945385 | 1.54676 | 3(Loss) | true |
| simdjson (reflection) | 1586.45 | 0.159384 | 6602.26ms | 108313 | 640 | 6.89251e+06 | 65110.9 | 0.348285 | 1.5599 | 4(Loss) | true |
| simdjson (ondemand) | 1205.79 | 0.105005 | 8569.38ms | 108313 | 640 | 5.17866e+06 | 85666.4 | 0.223457 | 2.05261 | 5(Loss) | true |
