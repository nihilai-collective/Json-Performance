
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12199.9 | 1.22269 | 405.357ms | 56369 | 160 | 464430 | 4406.4 | 0.731529 | 1(Win) | true |
| simdjson (reflection) | 10947.7 | 0.23174 | 493.933ms | 56369 | 2560 | 331493 | 4910.4 | 0.0325945 | 2(Loss) | true |
| Glaze | 3246 | 0.162763 | 1694.22ms | 56369 | 1280 | 930044 | 16561.2 | 0.268817 | 3(Loss) | true |
