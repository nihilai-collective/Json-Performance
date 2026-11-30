
----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4135.83 | 0.0883675 | 830.229ms | 4857 | 320 | 313.435 | 1119.97 | 0.0418714 | 1.2897 | 5.4719 | 0.868643 | 0.00053917 | 1.73718e-05 | 1.2868e-06 | 1(Win) | true |
| simdjson (ondemand) | 3623.47 | 0.0609426 | 845.461ms | 4857 | 4890 | 2967.81 | 1278.33 | 0.0373538 | 1.45264 | 6.01441 | 0.829731 | 0.000376704 | 2.51782e-05 | 5.93666e-06 | 2(Loss) | true |
