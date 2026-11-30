
----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2874.96 | 0.0215169 | 3828.51ms | 83958 | 4890 | 175603 | 27850.3 | 0.016308 | 1.76252 | 8.32375 | 1.49702 | 0.00388203 | 1.62536e-05 | 1.00839e-05 | 1(Win) | true |
| simdjson (ondemand) | 2182.22 | 0.0458306 | 4704.07ms | 83958 | 1280 | 361949 | 36691.3 | 0.16987 | 2.31662 | 10.9646 | 1.71624 | 0.00635025 | 1.2162e-05 | 6.61603e-06 | 2(Loss) | true |
