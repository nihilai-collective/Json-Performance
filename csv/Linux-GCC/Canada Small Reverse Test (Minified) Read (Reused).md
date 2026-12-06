
----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 849.765 | 0.0996631 | 1328.17ms | 4630 | 320 | 8581.9 | 5196.16 | 0.0567447 | 6.1047 | 27.4335 | 5.37948 | 0.00377632 | 6.88445e-05 | 1.82235e-05 | 1(Win) | true |
| simdjson (ondemand) | 805.89 | 0.0963151 | 1356.15ms | 4630 | 640 | 17823 | 5479.05 | 0.0389133 | 6.40798 | 31.8828 | 5.76549 | 0.00256041 | 3.34098e-05 | 2.69978e-06 | 2(Loss) | true |
