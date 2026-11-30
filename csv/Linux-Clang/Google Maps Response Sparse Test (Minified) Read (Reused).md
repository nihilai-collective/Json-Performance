
----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2288.11 | 0.410237 | 1235.47ms | 11812 | 80 | 32632.8 | 4923.2 | 0.0842238 | 2.22067 | 10.2116 | 1.82061 | 0.00319802 | 1.2699e-05 | 1.05825e-06 | 1(Win) | true |
| simdjson (ondemand) | 2127.6 | 0.0511 | 1263.81ms | 11812 | 1280 | 9369.53 | 5294.6 | 0.261829 | 2.39649 | 11.2783 | 1.79225 | 0.00312414 | 1.40879e-05 | 1.52123e-06 | 2(Loss) | true |
