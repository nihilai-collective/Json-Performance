
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 914.141 | 0.0896946 | 193.975ms | 1811 | 160 | 459.476 | 1889.32 | 0.0406727 | 1(Win) | true |
| Glaze | 770.487 | 1.39116 | 244.835ms | 1811 | 40 | 38897.5 | 2241.57 | 0.119478 | 2(Loss) | true |
| simdjson (ondemand) | 290.421 | 0.0752127 | 593.216ms | 1811 | 40 | 800.246 | 5946.9 | 0.087517 | 3(Loss) | true |
