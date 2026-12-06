
----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1047.5 | 0.0322679 | 1357.26ms | 6701 | 2560 | 9921 | 6100.81 | 0.0725969 | 4.88556 | 20.9293 | 4.08849 | 0.00472731 | 3.59088e-05 | 1.15421e-05 | 1(Win) | true |
| simdjson (ondemand) | 316.741 | 0.0503187 | 2783.06ms | 6701 | 640 | 65964.5 | 20176 | 0.0301966 | 16.2144 | 76.5102 | 16.0097 | 0.0355166 | 3.7541e-05 | 3.03126e-06 | 2(Loss) | true |
