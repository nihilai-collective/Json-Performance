
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2790.63 | 0.100304 | 139.541ms | 3808 | 80 | 136.306 | 1301.35 | 0.0269024 | 0.867788 | 1(Win) | true |
| simdjson (reflection) | 2546.4 | 0.106679 | 148.118ms | 3808 | 160 | 370.355 | 1426.17 | 0.154937 | 0.953588 | 2(Loss) | true |
| Jsonifier (two-stage) | 2361.75 | 0.138514 | 162.88ms | 3808 | 30 | 136.092 | 1537.67 | 0 | 1.02917 | 3(Loss) | true |
| Glaze | 2131.58 | 0.0649235 | 176.95ms | 3808 | 80 | 97.8783 | 1703.71 | 0.227659 | 1.14184 | 4(Loss) | true |
| simdjson (ondemand) | 1462.14 | 0.30129 | 255.636ms | 3808 | 2560 | 143360 | 2483.75 | 0.0592953 | 1.67407 | 5(Loss) | true |
