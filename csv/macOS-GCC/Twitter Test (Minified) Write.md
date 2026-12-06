
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16812.3 | 0.0531904 | 2804.86ms | 475954 | 80 | 16498.1 | 26998.4 | 0.0118511 | 1(Win) | true |
| simdjson (reflection) | 12214.5 | 0.120018 | 3765.38ms | 475954 | 1280 | 2.54616e+06 | 37161.2 | 0.110991 | 2(Loss) | true |
| Glaze | 4046.12 | 0.0989625 | 5718.18ms | 475954 | 2560 | 3.15526e+07 | 112183 | 0.0785942 | 3(Loss) | true |
