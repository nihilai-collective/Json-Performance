
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 924.089 | 0.113409 | 480.263ms | 4604 | 30 | 871.076 | 4751.4 | 0.0154317 | 2.6638 | 1(Win) | true |
| Jsonifier (two-stage) | 794.321 | 0.109279 | 546.085ms | 4604 | 30 | 1094.65 | 5527.63 | 0.0066329 | 3.10201 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 668.255 | 0.0865565 | 657.54ms | 4604 | 40 | 1293.74 | 6570.43 | 0.0338753 | 3.69046 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 665.566 | 0.239682 | 703.949ms | 4604 | 30 | 7500.31 | 6596.97 | 0.0460019 | 3.70493 | 3(Tie) | true |
| simdjson (ondemand) | 526.604 | 0.0721372 | 856.025ms | 4604 | 80 | 2894.09 | 8337.8 | 0.211232 | 4.68621 | 5(Loss) | true |
