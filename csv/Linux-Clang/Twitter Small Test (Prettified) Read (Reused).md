
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2806.1 | 0.0874596 | 853.218ms | 3808 | 320 | 409.971 | 1294.18 | 0.0432411 | 1.89353 | 7.20772 | 1.17857 | 0.00041032 | 7.05751e-05 | 1.1489e-05 | 1(Win) | true |
| simdjson (ondemand) | 2697.86 | 0.0250382 | 859.168ms | 3808 | 2560 | 290.805 | 1346.1 | 0.217505 | 1.96264 | 7.47111 | 1.10137 | 0.000343746 | 4.29811e-05 | 4.71868e-06 | 2(Loss) | true |
