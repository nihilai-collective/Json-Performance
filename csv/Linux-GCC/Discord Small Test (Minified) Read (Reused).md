
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2200.53 | 0.09358 | 956.204ms | 4857 | 640 | 2483.3 | 2104.95 | 0.0494616 | 2.38223 | 9.95347 | 1.84208 | 0.00121764 | 2.83097e-05 | 6.75571e-06 | 1(Win) | true |
| simdjson (ondemand) | 1722.28 | 0.0482849 | 1009.52ms | 4857 | 1280 | 2158.55 | 2689.46 | 0.037894 | 3.03634 | 12.1414 | 2.08339 | 0.00153532 | 3.47437e-05 | 2.73446e-06 | 2(Loss) | true |
