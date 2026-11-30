
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1429.43 | 1.63546 | 201.105ms | 2632 | 320 | 263926 | 1756 | 0.411711 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1085.3 | 1.01359 | 230.465ms | 2632 | 640 | 351704 | 2312.8 | 1.43198 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1075.62 | 1.29237 | 206.955ms | 2632 | 320 | 291054 | 2333.6 | 0.309491 | 2(Tie) | true |
| simdjson (reflection) | 990.4 | 0.505094 | 276.407ms | 2632 | 2560 | 419502 | 2534.4 | 0.515587 | 4(Loss) | true |
| simdjson (ondemand) | 924.997 | 1.41756 | 314.493ms | 2632 | 160 | 236754 | 2713.6 | 0.59312 | 5(Loss) | true |
