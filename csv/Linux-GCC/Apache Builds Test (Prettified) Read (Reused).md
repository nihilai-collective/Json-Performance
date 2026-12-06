
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2868.18 | 0.182614 | 5323.09ms | 124597 | 160 | 915773 | 41428.6 | 0.0184922 | 0.862675 | 1(Win) | true |
| Jsonifier (two-stage) | 2501.61 | 0.0639206 | 5947.37ms | 124597 | 2560 | 2.35992e+06 | 47499.3 | 0.183285 | 0.989142 | 2(Loss) | true |
| simdjson (reflection) | 2365.97 | 0.0641342 | 6208.01ms | 124597 | 2560 | 2.65592e+06 | 50222.4 | 0.206676 | 1.04589 | 3(Loss) | true |
| simdjson (ondemand) | 2267.7 | 0.0730846 | 6388.32ms | 124597 | 2560 | 3.75438e+06 | 52399 | 0.24901 | 1.09124 | 4(Loss) | true |
| Glaze | 2226.47 | 0.174548 | 6475.8ms | 124597 | 320 | 2.77692e+06 | 53369.3 | 0.0130124 | 1.11145 | 5(Loss) | true |
