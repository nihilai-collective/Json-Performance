
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2785.77 | 0.152945 | 3726.86ms | 108313 | 320 | 1.02918e+06 | 37079.6 | 0.384861 | 0.888111 | 1(Win) | true |
| Jsonifier (two-stage) | 2272.41 | 0.0873652 | 4560.09ms | 108313 | 1280 | 2.0187e+06 | 45456.2 | 0.0247035 | 1.08886 | 2(Loss) | true |
| Glaze | 1672.61 | 0.0982419 | 6113ms | 108313 | 640 | 2.35585e+06 | 61757.1 | 0.0817986 | 1.47952 | 3(Loss) | true |
| simdjson (reflection) | 1647.02 | 0.119344 | 6199.5ms | 108313 | 640 | 3.58547e+06 | 62716.5 | 0.133344 | 1.50253 | 4(Loss) | true |
| simdjson (ondemand) | 1268.21 | 0.0822717 | 8258.31ms | 108313 | 1280 | 5.74761e+06 | 81449.5 | 0.28924 | 1.95159 | 5(Loss) | true |
