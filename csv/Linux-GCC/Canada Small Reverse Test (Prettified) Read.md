
----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1733.58 | 0.0273882 | 1357.73ms | 11579 | 4890 | 14883.1 | 6369.83 | 0.0317177 | 2.97036 | 13.5896 | 2.61724 | 0.00166522 | 3.38742e-05 | 1.24865e-05 | 1(Win) | true |
| simdjson (ondemand) | 1616.33 | 0.0795506 | 1401.07ms | 11579 | 640 | 18903.7 | 6831.88 | 0.090971 | 3.1836 | 15.2845 | 2.73348 | 0.00133998 | 1.90269e-05 | 5.80253e-06 | 2(Loss) | true |
