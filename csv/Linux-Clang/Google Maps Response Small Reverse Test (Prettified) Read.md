
----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1491.4 | 0.044697 | 1327.07ms | 9378 | 4890 | 35131.3 | 5996.73 | 0.025387 | 3.4289 | 14.641 | 2.88407 | 0.00593263 | 3.02235e-05 | 8.63527e-06 | 1(Win) | true |
| simdjson (ondemand) | 1487.57 | 0.0363092 | 1328.23ms | 9378 | 4890 | 23302.8 | 6012.2 | 0.0433393 | 3.4373 | 15.8712 | 2.83491 | 0.00504636 | 3.40396e-05 | 1.25604e-05 | 2(Loss) | true |
