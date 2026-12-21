import React from 'react';
import {AbsoluteFill, Composition, OffthreadVideo, registerRoot, staticFile, useCurrentFrame, useVideoConfig} from 'remotion';

const chapters = [
  [0, 'Story', 'Open the trunk and inspect the tape.'],
  [141, 'Side B', 'Listen to the tape and search the lining.'],
  [366, 'On the road', 'Get behind the wheel and pull away.'],
  [484, 'Movement', 'Sprint, jump and recover from a fall.'],
  [635, 'Practice range', 'Aim, fire, reload and switch weapons.'],
];

function Review() {
  const frame = useCurrentFrame();
  const {durationInFrames, fps} = useVideoConfig();
  const [, title, description] = chapters.filter(([start]) => frame >= start).at(-1);
  return <AbsoluteFill style={{backgroundColor:'#101720', color:'#f7f2e6', fontFamily:'sans-serif'}}>
    <OffthreadVideo src={staticFile('Gameplay-06.mp4')} style={{width:1152, height:648, margin:'0 auto'}}/>
    <div style={{display:'flex', alignItems:'center', gap:24, padding:'0 64px', height:68, fontSize:22}}>
      <strong style={{color:'#ffbd67'}}>THE FALLEN</strong>
      <b>{title}</b>
      <span>{description}</span>
      <span style={{marginLeft:'auto',fontVariantNumeric:'tabular-nums'}}>00:{String(Math.floor(frame/fps)).padStart(2,'0')}</span>
    </div>
    <div style={{height:4, width:(frame+1)/durationInFrames*100+'%', backgroundColor:'#ffbd67'}}/>
  </AbsoluteFill>;
}

const Root = () => <Composition id="GameplayReview" component={Review} width={1280} height={720} fps={24} durationInFrames={773}/>;
registerRoot(Root);
