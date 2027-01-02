import { defineConfig } from 'vitepress'

const rawBase = process.env.SITE_BASE ?? '/bloodnotes/'
const base = rawBase.endsWith('/') ? rawBase : `${rawBase}/`
const description =
  'Handwritten notes that live in plain .bnote files you own, for Android and Linux, written in Blood. Sync the folder with Syncthing; ink stays vector-sharp at any zoom.'

export default defineConfig({
  base,
  title: 'Bloodnotes',
  titleTemplate: false,
  description,
  lang: 'en-US',
  appearance: false,
  head: [
    ['link', { rel: 'icon', type: 'image/svg+xml', href: `${base}logo.svg` }],
    ['meta', { name: 'theme-color', content: '#4C5BF5' }],
    ['meta', { property: 'og:title', content: 'Bloodnotes — handwritten notes in plain files' }],
    ['meta', { property: 'og:description', content: description }],
    ['meta', { property: 'og:type', content: 'website' }],
    ['meta', { property: 'og:image', content: 'https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/editor.png' }],
    ['meta', { name: 'twitter:card', content: 'summary_large_image' }]
  ],
  themeConfig: {
    logo: '/logo.svg',
    siteTitle: 'Bloodnotes',
    nav: [
      { text: 'Features', link: '/#features' },
      { text: 'Screenshots', link: '/#screenshots' },
      { text: 'Guide', link: '/guide' },
      { text: 'Download', link: '/#download' }
    ],
    socialLinks: [
      { icon: 'github', link: 'https://github.com/paperbenni-bot/bloodnotes' }
    ],
    outline: {
      level: [2, 3],
      label: 'On this page'
    },
    footer: {
      message: 'Released under the MIT License. Written in Blood.',
      copyright: 'Copyright © 2026 paperbenni-bot'
    }
  }
})
