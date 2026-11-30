
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27046.4 | 0.108835 | 43.4133ms | 11521 | 160 | 31.2766 | 406.238 | 0.0307796 | 0.0852693 | 1(Win) | true |
| Glaze | 5149.29 | 0.174495 | 222.082ms | 11521 | 4890 | 67789.2 | 2133.75 | 0.301694 | 0.474641 | 2(Loss) | true |
| simdjson (reflection) | 548.601 | 0.11999 | 2036.84ms | 11521 | 2560 | 1.47841e+06 | 20027.8 | 0.0491321 | 4.50667 | 3(Loss) | true |
