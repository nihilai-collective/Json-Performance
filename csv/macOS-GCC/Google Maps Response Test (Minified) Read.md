
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1851.24 | 0.170694 | 613.342ms | 11812 | 1280 | 138092 | 6085 | 0.121463 | 1(Win) | true |
| Jsonifier (two-stage) | 1445.17 | 0.290257 | 788.768ms | 11812 | 640 | 327608 | 7794.8 | 0.29165 | 2(Loss) | true |
| simdjson (reflection) | 1239.62 | 0.101785 | 925.468ms | 11812 | 2560 | 219016 | 9087.3 | 0.121999 | 3(Loss) | true |
| Glaze | 1091.11 | 0.173472 | 1041.01ms | 11812 | 1280 | 410562 | 10324.2 | 0.276254 | 4(Loss) | true |
| simdjson (ondemand) | 774.927 | 0.142087 | 1463.31ms | 11812 | 1280 | 546068 | 14536.6 | 0.33545 | 5(Loss) | true |
