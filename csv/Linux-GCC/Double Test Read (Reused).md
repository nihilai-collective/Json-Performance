
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1311.67 | 0.0721506 | 134.386ms | 1811 | 40 | 36.1019 | 1316.72 | 0.0183502 | 1.84872 | 1(Win) | true |
| Glaze | 1115.66 | 0.0663924 | 169.678ms | 1811 | 40 | 42.2538 | 1548.05 | 0.154195 | 2.18355 | 2(Loss) | true |
| simdjson (ondemand) | 392.644 | 0.221291 | 456.432ms | 1811 | 40 | 3789.87 | 4398.65 | 0.888782 | 6.26807 | 3(Loss) | true |
| simdjson (reflection) | 364.545 | 0.275168 | 483.827ms | 1811 | 40 | 6798.16 | 4737.7 | 0.220436 | 6.75334 | 4(Loss) | true |
