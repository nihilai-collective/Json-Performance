
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2023.76 | 0.185365 | 2633.1ms | 56369 | 4890 | 1.18557e+07 | 26563.3 | 0.147273 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1514.96 | 0.166245 | 3850.3ms | 56369 | 2560 | 8.90878e+06 | 35484.6 | 0.0983163 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1514.88 | 0.188225 | 3671.05ms | 56369 | 2560 | 1.14214e+07 | 35486.4 | 0.0300388 | 2(Tie) | true |
| simdjson (ondemand) | 660.545 | 0.210409 | 8710.5ms | 56369 | 4890 | 1.43388e+08 | 81383.9 | 3.50486 | 4(Loss) | true |
