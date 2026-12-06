
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2152.62 | 0.096304 | 2420.1ms | 53331 | 2560 | 1.32542e+06 | 23627.2 | 0.314496 | 1.14882 | 1(Win) | true |
| simdjson (reflection) | 1885.06 | 0.0634709 | 2727.45ms | 53331 | 4890 | 1.43406e+06 | 26980.7 | 0.108731 | 1.31205 | 2(Loss) | true |
| Jsonifier (two-stage) | 1808.43 | 0.119969 | 2760.76ms | 53331 | 1280 | 1.45715e+06 | 28124.1 | 0.0628541 | 1.36757 | 3(Loss) | true |
| Glaze | 1542.15 | 0.105921 | 3354.9ms | 53331 | 2560 | 3.12402e+06 | 32980.2 | 0.134802 | 1.60406 | 4(Loss) | true |
| simdjson (ondemand) | 1341.15 | 0.207557 | 3822.78ms | 53331 | 320 | 1.98257e+06 | 37922.8 | 0.149973 | 1.84475 | 5(Loss) | true |
