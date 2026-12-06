
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1667.93 | 0.695582 | 153.018ms | 2632 | 2560 | 280512 | 1504.9 | 0.258484 | 1(Win) | true |
| Jsonifier (two-stage) | 1528.95 | 0.464042 | 166.86ms | 2632 | 4890 | 283798 | 1641.7 | 0.317639 | 2(Loss) | true |
| Glaze | 1288.25 | 0.231254 | 198.524ms | 2632 | 4890 | 99278.6 | 1948.43 | 0.263829 | 3(Loss) | true |
| simdjson (reflection) | 1189.14 | 0.237052 | 215.906ms | 2632 | 4890 | 122433 | 2110.82 | 0.400034 | 4(Loss) | true |
| simdjson (ondemand) | 1022.35 | 0.46228 | 248.109ms | 2632 | 2560 | 329779 | 2455.2 | 0.00814531 | 5(Loss) | true |
