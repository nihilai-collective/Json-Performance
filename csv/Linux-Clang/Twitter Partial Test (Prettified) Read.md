
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11065.7 | 0.12215 | 5558.83ms | 631514 | 2560 | 1.13144e+07 | 54425.5 | 1.31992 | 0.223583 | 1(Win) | true |
| Jsonifier (two-stage) | 10894.9 | 0.270519 | 5583.08ms | 631514 | 160 | 3.57795e+06 | 55278.9 | 0.204212 | 0.227052 | 2(Loss) | true |
| simdjson (ondemand) | 8741.77 | 0.0854783 | 6991.8ms | 631514 | 1280 | 4.43904e+06 | 68894.4 | 0.0364822 | 0.283031 | 3(Loss) | true |
| Glaze | 4036.14 | 0.132582 | 7601.44ms | 631514 | 160 | 6.26214e+06 | 149217 | 0.671863 | 0.613304 | 4(Loss) | true |
