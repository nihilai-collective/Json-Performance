
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11576.4 | 0.320912 | 757.878ms | 4857 | 4890 | 8062.56 | 400.126 | 0.363649 | 0.488647 | 1.53366 | 0.242125 | 0.000206309 | 5.35562e-05 | 2.3073e-05 | 1(Win) | true |
| simdjson (reflection) | 8854.96 | 0.0637257 | 770.849ms | 4857 | 2560 | 284.468 | 523.096 | 0.135576 | 0.626333 | 1.93515 | 0.296685 | 0.00020613 | 6.16057e-05 | 3.2733e-05 | 2(Loss) | true |
| Glaze | 4931.36 | 0.274322 | 813.159ms | 4857 | 4890 | 32466.5 | 939.294 | 0.0589413 | 1.08963 | 3.23286 | 0.496603 | 0.000211109 | 2.21467e-05 | 7.91555e-06 | 3(Loss) | true |
