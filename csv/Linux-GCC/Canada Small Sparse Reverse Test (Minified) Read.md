
----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5638.18 | 0.137668 | 791.899ms | 4630 | 1280 | 1487.86 | 783.145 | 0.00169586 | 0.95283 | 5.08056 | 0.836069 | 0.00069975 | 1.95734e-05 | 4.04968e-06 | 1(Win) | true |
| simdjson (ondemand) | 4991.58 | 0.108862 | 802.822ms | 4630 | 640 | 593.5 | 884.592 | 0.0737111 | 1.08084 | 5.58618 | 0.820086 | 0.000833558 | 1.01242e-05 | 1.01242e-06 | 2(Loss) | true |
