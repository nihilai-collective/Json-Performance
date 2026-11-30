
----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11354.1 | 0.0847136 | 220.781ms | 24893 | 30 | 94.1195 | 2090.87 | 0.0526375 | 0.215122 | 1(Win) | true |
| Glaze | 3904.7 | 0.200558 | 623.64ms | 24579 | 1280 | 185542 | 6003.12 | 0.0231704 | 0.63117 | 2(Loss) | true |
| simdjson (reflection) | 530.643 | 0.182025 | 4556.87ms | 24893 | 640 | 4.24418e+06 | 44737.8 | 0.39937 | 4.6619 | 3(Loss) | true |
