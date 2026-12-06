
----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2622.46 | 0.0686593 | 4167.93ms | 94653 | 160 | 89365.4 | 34421.2 | 0.00724534 | 1.92964 | 9.33597 | 1.65689 | 0.0047 | 2.77329e-06 | 5.28245e-07 | 1(Win) | true |
| simdjson (ondemand) | 1793.62 | 0.0981723 | 5691.84ms | 94653 | 80 | 195287 | 50327.2 | 0.203773 | 2.81829 | 10.682 | 1.98787 | 0.0113865 | 5.15039e-06 | 1.18855e-06 | 2(Loss) | true |
