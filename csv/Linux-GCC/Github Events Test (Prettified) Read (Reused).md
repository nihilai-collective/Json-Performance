
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1932.61 | 0.0465983 | 4501.79ms | 65103 | 1280 | 286857 | 32126.1 | 0.0866407 | 2.64658 | 9.62797 | 1.7205 | 0.0083753 | 1.32242e-05 | 4.72808e-06 | 1(Win) | true |
| simdjson (ondemand) | 1500.71 | 0.0586956 | 5420.06ms | 65103 | 640 | 377396 | 41371.7 | 0.0105586 | 3.3849 | 12.9796 | 2.46541 | 0.0131814 | 1.84083e-05 | 6.40811e-06 | 2(Loss) | true |
