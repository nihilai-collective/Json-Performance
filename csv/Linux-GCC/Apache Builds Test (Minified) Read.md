
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1847.04 | 0.0344741 | 5653.97ms | 94653 | 1280 | 363339 | 48871.8 | 0.0652482 | 2.72556 | 12.3327 | 2.38565 | 0.00739205 | 1.89178e-05 | 1.33547e-05 | 1(Win) | true |
| Glaze | 1406.06 | 0.0320303 | 7176.69ms | 94653 | 4890 | 2.06773e+06 | 64199.5 | 0.41373 | 3.57022 | 15.538 | 3.09688 | 0.0121073 | 1.58258e-05 | 9.47817e-06 | 2(Loss) | true |
| simdjson (reflection) | 1400.15 | 0.0374292 | 7188.65ms | 94653 | 1280 | 745330 | 64470.2 | 0.0507656 | 3.57806 | 14.1828 | 2.60921 | 0.00750279 | 1.81337e-05 | 1.16874e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1382.78 | 0.043725 | 7283.6ms | 94653 | 640 | 521441 | 65280.3 | 0.101329 | 3.63815 | 14.4632 | 2.89445 | 0.0111542 | 2.42333e-05 | 1.67553e-05 | 4(Loss) | true |
| Jsonifier (two-stage) | 1379.34 | 0.0484917 | 7289.82ms | 94653 | 4890 | 4.92461e+06 | 65443.2 | 0.103243 | 3.62161 | 16.3086 | 2.90689 | 0.0128317 | 2.56561e-05 | 1.83211e-05 | 5(Loss) | true |
