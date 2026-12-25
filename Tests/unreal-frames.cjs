// Playwright checks actual UE viewport captures. Game inputs are exercised in -FallenTour.
const {chromium}=require('playwright');
const assert=require('node:assert/strict');
const fs=require('node:fs/promises');
const path=require('node:path');
(async()=>{
    const browser=await chromium.launch({executablePath:process.env.FALLEN_CHROMIUM,headless:true});
    try{
        const page=await browser.newPage();
        const folder=path.join(process.env.FALLEN_PROJECT||'../FallenUE','Saved/FinalTour');
        let previous;
        for(const n of [10,85,155,250,302,345,395,453,496,560,635,710,772,802,844]){
            const png=await fs.readFile(path.join(folder,'F'+String(n).padStart(4,'0')+'.png'));
            const pixels=await page.evaluate(async data=>{
                const img=new Image();
                img.src='data:image/png;base64,'+data;
                await img.decode();
                const c=document.createElement('canvas');
                c.width=96;c.height=54;
                const ctx=c.getContext('2d');
                ctx.drawImage(img,0,0,96,54);
                const rgba=ctx.getImageData(0,0,96,54).data;
                return Array.from({length:96*54},(_,i)=>rgba[4*i+1]);
            },png.toString('base64'));
            assert.ok(Math.max(...pixels)-Math.min(...pixels)>80,'contrast '+n);
            if(previous)assert.ok(pixels.some((p,i)=>Math.abs(p-previous[i])>30),'duplicate '+n);
            previous=pixels;
        }
        console.log('15 Unreal viewport samples checked in Chromium');
    }finally{await browser.close();}
})().catch(err=>{console.error(err);process.exitCode=1;});
