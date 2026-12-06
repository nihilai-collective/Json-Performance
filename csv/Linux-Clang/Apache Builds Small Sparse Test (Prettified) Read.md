
----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3816.54 | 0.047166 | 796.656ms | 3370 | 4890 | 771.413 | 842.093 | 0.0837668 | 1.40846 | 5.7822 | 0.947775 | 0.000405964 | 3.96862e-05 | 5.82549e-06 | 1(Win) | true |
| simdjson (ondemand) | 3044.7 | 0.271536 | 820.769ms | 3370 | 30 | 246.461 | 1055.57 | 0.0694247 | 1.75611 | 6.52047 | 1.03056 | 0.00218595 | 0 | 0 | 2(Loss) | true |
