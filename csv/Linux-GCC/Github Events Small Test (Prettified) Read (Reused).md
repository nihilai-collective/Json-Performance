
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1820.87 | 0.0772117 | 837.204ms | 2158 | 1280 | 974.817 | 1130.25 | 0.0437734 | 2.93141 | 10.4411 | 1.80306 | 0.000465202 | 8.18177e-05 | 1.08608e-05 | 1(Win) | true |
| simdjson (ondemand) | 1743.58 | 0.0905922 | 845.019ms | 2158 | 160 | 182.944 | 1180.34 | 0.0619907 | 3.06991 | 10.9648 | 1.96849 | 0.000463392 | 5.7924e-05 | 2.8962e-06 | 2(Loss) | true |
