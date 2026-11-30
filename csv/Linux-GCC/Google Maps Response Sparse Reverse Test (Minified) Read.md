
----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1931.57 | 0.0756438 | 1309.43ms | 11812 | 640 | 12455.2 | 5831.93 | 0.109407 | 2.63397 | 12.9768 | 2.45386 | 0.00669526 | 2.06358e-05 | 7.67228e-06 | 1(Win) | true |
| simdjson (ondemand) | 1721.2 | 0.0238309 | 1376.87ms | 11812 | 4890 | 11895.3 | 6544.75 | 0.0767257 | 2.98133 | 13.7261 | 2.39341 | 0.00641566 | 1.72089e-05 | 3.47988e-06 | 2(Loss) | true |
