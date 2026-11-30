
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10136.4 | 0.0991048 | 961.614ms | 24893 | 2560 | 13791.6 | 2342.03 | 0.0777965 | 0.51429 | 1.50098 | 0.216406 | 7.63581e-05 | 1.78106e-05 | 6.4024e-06 | 1(Win) | true |
| Glaze | 3538.26 | 0.0811662 | 1390.61ms | 24579 | 4890 | 141387 | 6624.84 | 0.0750334 | 1.45769 | 3.92229 | 0.474714 | 0.000283556 | 2.28635e-05 | 7.42982e-06 | 2(Loss) | true |
| simdjson (reflection) | 540.016 | 0.216307 | 5148.76ms | 24893 | 1280 | 1.15742e+07 | 43961.3 | 0.114171 | 9.39588 | 35.5943 | 5.71133 | 0.0074179 | 0.000167341 | 9.92059e-05 | 3(Loss) | true |
