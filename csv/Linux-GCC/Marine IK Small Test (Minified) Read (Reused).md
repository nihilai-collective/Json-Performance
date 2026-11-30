
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 900.835 | 0.06263 | 1296.51ms | 4604 | 1280 | 11927.6 | 4874.05 | 0.0460237 | 5.72317 | 23.2144 | 4.53562 | 0.00480594 | 8.9596e-05 | 5.07371e-05 | 1(Win) | true |
| simdjson (ondemand) | 627.512 | 0.067851 | 1513.81ms | 4604 | 640 | 14425.1 | 6997.02 | 0.0716443 | 8.18011 | 32.5695 | 6.07908 | 0.00990273 | 4.68343e-05 | 7.46633e-06 | 2(Loss) | true |
