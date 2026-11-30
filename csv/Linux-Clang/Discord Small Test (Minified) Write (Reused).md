
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11205.4 | 0.343193 | 777.1ms | 4857 | 2560 | 5152.25 | 413.371 | 0.214306 | 0.495142 | 1.64237 | 0.241919 | 0.000206693 | 1.60046e-05 | 3.45828e-06 | 1(Win) | true |
| Glaze | 3706.4 | 0.286159 | 859.654ms | 4857 | 2560 | 32740.7 | 1249.73 | 0.31034 | 1.40257 | 3.68582 | 0.525428 | 0.0002194 | 3.17679e-05 | 8.12294e-06 | 2(Loss) | true |
