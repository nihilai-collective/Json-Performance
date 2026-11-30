
----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4395.69 | 0.0950301 | 831.839ms | 4857 | 1280 | 1283.55 | 1053.76 | 0.0550552 | 1.20696 | 5.24954 | 0.815524 | 0.000361592 | 2.42884e-05 | 7.72082e-06 | 1(Win) | true |
| simdjson (ondemand) | 3722.07 | 0.0525146 | 842.198ms | 4857 | 2560 | 1093.37 | 1244.47 | 0.0304251 | 1.41739 | 5.93515 | 0.827466 | 0.000307868 | 4.351e-05 | 1.65676e-05 | 2(Loss) | true |
