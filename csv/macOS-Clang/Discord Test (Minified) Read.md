
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1916.19 | 0.501534 | 2747.48ms | 56369 | 1280 | 2.53405e+07 | 28054.5 | 0.259694 | 1(Win) | true |
| Jsonifier (two-stage) | 1322.78 | 0.912601 | 4008.71ms | 56369 | 160 | 2.20082e+07 | 40639.8 | 0.0249846 | 2(Loss) | true |
| Glaze | 1273.9 | 0.518783 | 4400.4ms | 56369 | 640 | 3.06736e+07 | 42199.4 | 1.04952 | 3(Loss) | true |
| simdjson (ondemand) | 586.1 | 0.37443 | 8948.88ms | 56369 | 1280 | 1.50969e+08 | 91720.9 | 2.80124 | 4(Loss) | true |
