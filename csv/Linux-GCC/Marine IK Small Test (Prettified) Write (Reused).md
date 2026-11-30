
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11209.5 | 0.0979549 | 215.246ms | 24893 | 30 | 129.109 | 2117.83 | 0.506209 | 0.217942 | 1(Win) | true |
| Glaze | 3844.85 | 0.0530545 | 615.435ms | 24579 | 80 | 836.958 | 6096.56 | 0.244793 | 0.641072 | 2(Loss) | true |
| simdjson (reflection) | 522.915 | 0.0666372 | 4532.03ms | 24893 | 4890 | 4.47543e+06 | 45399 | 0.140099 | 4.73155 | 3(Loss) | true |
