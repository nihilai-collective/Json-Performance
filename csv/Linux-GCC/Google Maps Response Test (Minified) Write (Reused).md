
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13686.3 | 0.080104 | 811.481ms | 11812 | 2560 | 1112.81 | 823.069 | 0.0513301 | 0.386591 | 1.82501 | 0.210718 | 8.49904e-05 | 9.65649e-06 | 2.05035e-06 | 1(Win) | true |
| simdjson (reflection) | 10383.3 | 0.146725 | 842.058ms | 11812 | 160 | 405.416 | 1084.89 | 0.266286 | 0.505865 | 2.28149 | 0.332205 | 0.000122757 | 2.22232e-05 | 5.29123e-07 | 2(Loss) | true |
| Glaze | 4930.43 | 0.0940179 | 961.414ms | 11812 | 4890 | 22563.6 | 2284.75 | 0.0990334 | 1.03436 | 4.35083 | 0.655943 | 0.000149029 | 2.35801e-05 | 6.14605e-06 | 3(Loss) | true |
