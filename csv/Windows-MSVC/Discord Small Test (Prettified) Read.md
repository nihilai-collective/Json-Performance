
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1212.63 | 0.256027 | 548.005ms | 6701 | 40 | 7282.05 | 5270 | 0.572519 | 2.02964 | 1(Win) | true |
| Jsonifier (two-stage) | 1152.38 | 0.364842 | 578.773ms | 6701 | 2560 | 1.04794e+06 | 5545.55 | 0.229106 | 2.13663 | 2(Loss) | true |
| Glaze | 981.643 | 0.248951 | 667.003ms | 6701 | 2560 | 672419 | 6510.08 | 0.00599995 | 2.50925 | 3(Loss) | true |
| simdjson (ondemand) | 530.485 | 0.213345 | 739.312ms | 6701 | 30 | 19816.1 | 12046.7 | 0.0830795 | 4.64981 | 4(Loss) | true |
