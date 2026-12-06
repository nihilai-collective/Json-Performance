
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1871.58 | 0.257682 | 2996.99ms | 56369 | 40 | 219125 | 28723.2 | 0.0297 | 1(Win) | true |
| Glaze | 1503.35 | 0.0539887 | 3621.01ms | 56369 | 4890 | 1.82253e+06 | 35758.5 | 0.233132 | 2(Loss) | true |
| Jsonifier (two-stage) | 1441.23 | 0.151463 | 3741.1ms | 56369 | 2560 | 8.17085e+06 | 37299.8 | 0.0531116 | 3(Loss) | true |
| simdjson (reflection) | 1163.88 | 0.103453 | 4655.14ms | 56369 | 1280 | 2.92254e+06 | 46188.2 | 0.0670717 | 4(Loss) | true |
| simdjson (ondemand) | 1027.64 | 0.265784 | 5762.39ms | 56369 | 160 | 3.09301e+06 | 52312 | 0.0949057 | 5(Loss) | true |
