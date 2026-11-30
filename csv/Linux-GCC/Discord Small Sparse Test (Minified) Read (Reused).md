
----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5050.68 | 0.125604 | 818.486ms | 4857 | 640 | 849.232 | 917.103 | 0.101646 | 1.05863 | 4.7064 | 0.694256 | 0.000619274 | 1.44765e-05 | 9.65102e-07 | 1(Win) | true |
| simdjson (ondemand) | 4231.83 | 0.13812 | 828.752ms | 4857 | 1280 | 2925.54 | 1094.56 | 0.0251179 | 1.26288 | 5.38872 | 0.704962 | 0.000586139 | 3.79607e-05 | 1.96237e-05 | 2(Loss) | true |
