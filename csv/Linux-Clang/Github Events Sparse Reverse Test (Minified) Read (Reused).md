
----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6189.05 | 0.107354 | 1570.56ms | 53331 | 30 | 2334.92 | 8217.8 | 0.0344661 | 0.836518 | 4.07367 | 0.677448 | 0.00160257 | 3.12514e-06 | 6.25027e-07 | 1(Win) | true |
| simdjson (ondemand) | 4280.2 | 0.0677199 | 1927.47ms | 53331 | 320 | 20721.2 | 11882.7 | 0.0404836 | 1.20718 | 5.73741 | 0.910371 | 0.0022518 | 5.15648e-06 | 1.87508e-06 | 2(Loss) | true |
