
----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2026.67 | 0.0792757 | 1360.69ms | 11579 | 640 | 11940.9 | 5448.64 | 0.0568699 | 2.554 | 11.778 | 2.2065 | 0.000626943 | 1.24147e-05 | 1.48437e-06 | 1(Win) | true |
| simdjson (ondemand) | 1893.33 | 0.0672391 | 1409.65ms | 11579 | 1280 | 19685.3 | 5832.36 | 0.0520798 | 2.71634 | 13.3057 | 2.28975 | 0.000779091 | 1.61931e-05 | 2.22655e-06 | 2(Loss) | true |
