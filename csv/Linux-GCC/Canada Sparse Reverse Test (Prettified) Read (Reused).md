
----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9649.5 | 0.049538 | 6882.11ms | 5373214 | 640 | 4.4291e+07 | 531043 | 0.00447165 | 0.528332 | 2.48236 | 0.318189 | 0.000987588 | 0.0586768 | 3.05625e-06 | 1(Win) | true |
| simdjson (ondemand) | 8499.68 | 0.0952289 | 7746.83ms | 5373214 | 80 | 2.63688e+07 | 602881 | 0.0416777 | 0.596051 | 2.79821 | 0.322386 | 0.000942083 | 0.0588057 | 4.53872e-06 | 2(Loss) | true |
