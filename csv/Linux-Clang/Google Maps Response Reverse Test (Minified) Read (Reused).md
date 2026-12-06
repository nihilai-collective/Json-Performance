
----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 833.085 | 0.0202211 | 2130.09ms | 11812 | 4890 | 36558.4 | 13521.8 | 0.0495685 | 6.15859 | 28.3991 | 5.7379 | 0.0147648 | 2.90336e-05 | 9.10654e-06 | 1(Win) | true |
| simdjson (ondemand) | 735.642 | 0.0525393 | 2295.51ms | 11812 | 640 | 41424.9 | 15312.9 | 0.0408293 | 6.88617 | 32.0755 | 5.87775 | 0.0148408 | 1.82547e-05 | 6.61404e-07 | 2(Loss) | true |
