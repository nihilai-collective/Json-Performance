
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 29053.9 | 0.120538 | 40.4988ms | 11521 | 320 | 66.4918 | 378.169 | 0.10731 | 0.079494 | 1(Win) | true |
| Glaze | 5355.54 | 0.0640939 | 209.395ms | 11521 | 160 | 276.648 | 2051.57 | 0.146443 | 0.456329 | 2(Loss) | true |
| simdjson (reflection) | 570.915 | 0.0951761 | 1923.63ms | 11521 | 4890 | 1.6406e+06 | 19245 | 0.191882 | 4.33052 | 3(Loss) | true |
